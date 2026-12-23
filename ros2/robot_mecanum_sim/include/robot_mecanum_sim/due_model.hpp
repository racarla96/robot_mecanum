// Arduino Due simulado, sin ROS: el lazo de firmware/due_ros2serial/src/main.cpp más los cuatro motores.
//
// Usa el código del firmware (config.h, kinematics.h, wheel_controller.h, battery_monitor.h, idle_release.h). Lo que en main.cpp
// depende de Arduino (encoders, driver, INA226) se sustituye aquí por su modelo. Si cambia controlStep() en el
// firmware, hay que cambiarlo también aquí.
#pragma once

#include <array>
#include <cmath>
#include <cstdint>

#include "battery_monitor.h"
#include "config.h"
#include "idle_release.h"
#include "kinematics.h"
#include "wheel_controller.h"

namespace robot_mecanum_sim
{

constexpr size_t kWheels = 4;  // FL, FR, RL, RR
using Wheels = std::array<double, kWheels>;

/// Pololu 37D 70:1 en el eje de salida (docs/identificacion_motor.md y modelado/).
struct MotorParams
{
  double R = 2.3;    // [ohm]
  double Kt = 0.51;  // [N·m/A]
  Wheels Ke{0.678, 0.678, 0.687, 0.698};  // [V·s/rad]; M1..M4 -> FL, FR, RL, RR (asignación supuesta)
};

class DueModel
{
public:
  explicit DueModel(const MotorParams & motor = {}) : motor_(motor) {}

  /// Arranque del Due: posición de los encoders y batería en reposo.
  void begin(const Wheels & position, double battery_v)
  {
    for (size_t i = 0; i < kWheels; ++i) {
      offset_[i] = position[i];
      last_counts_[i] = 0;
      controllers_[i].reset();
      ref_[i] = pos_[i] = vel_[i] = 0.0F;
      pwm_[i] = 0;
    }
    cycle_ = 0;
    active_ = false;
    battery_ = BatteryMonitor(CELL_WARN_V, CELL_CUTOFF_V, CUTOFF_DELAY_MS, BATTERY_ABSENT_V);
    battery_.begin(static_cast<float>(battery_v));
    idle_release_ = IdleRelease(IDLE_RELEASE_MS, IDLE_REF_EPSILON);
  }

  void onWheelCmd(const std::array<float, kWheels> & w, double now_s)
  {
    for (size_t i = 0; i < kWheels; ++i) {ref_[i] = w[i];}
    MecanumKinematics::limit(ref_, MAX_WHEEL_SPEED);
    last_command_s_ = now_s;
    active_ = true;
  }

  void onCmdVel(const Twist2D & v, double now_s)
  {
    kinematics_.inverse(v, ref_);
    MecanumKinematics::limit(ref_, MAX_WHEEL_SPEED);
    last_command_s_ = now_s;
    active_ = true;
  }

  /// controlStep() del firmware. Llamar cada CONTROL_PERIOD_US de tiempo simulado.
  void controlStep(const Wheels & position, double battery_v, double now_s)
  {
    constexpr float dt = CONTROL_PERIOD_US * 1e-6F;
    for (size_t i = 0; i < kWheels; ++i) {
      const auto counts = static_cast<int32_t>(std::floor((position[i] - offset_[i]) / kRadPerCount));
      vel_[i] = static_cast<float>((counts - last_counts_[i]) * kRadPerCount) / dt;
      pos_[i] = static_cast<float>(counts * kRadPerCount);
      last_counts_[i] = counts;
    }

    if (active_ && (now_s - last_command_s_) * 1e3 > COMMAND_TIMEOUT_MS) {
      active_ = false;
      for (float & r : ref_) {r = 0.0F;}
    }

#if MOTOR_SUPPLY_REGULATED
    supply_v_ = MOTOR_NOMINAL_V;
#else
    supply_v_ = battery_.voltage() > BATTERY_ABSENT_V ? battery_.voltage() : MOTOR_NOMINAL_V;
#endif

    const bool idle = idle_release_.update(ref_, static_cast<uint32_t>(now_s * 1e3));
    for (size_t i = 0; i < kWheels; ++i) {
      if (!battery_.motorsAllowed() || !active_ || idle) {
        controllers_[i].reset();
        pwm_[i] = 0;
      } else {
        pwm_[i] = voltageToPwm(controllers_[i].update(ref_[i], vel_[i], supply_v_), supply_v_);
      }
    }

    ++cycle_;
    if (cycle_ % 4 == 0) {  // 10 Hz
      battery_.update(static_cast<float>(battery_v), static_cast<uint32_t>(now_s * 1e3));
      if (!battery_.motorsAllowed()) {pwm_.fill(0);}
    }
  }

  /// Par de cada motor en el eje de la rueda [N·m]. PWM = 0 es RELEASE: el motor queda suelto y no hace par.
  Wheels motorTorque(const Wheels & velocity)
  {
    Wheels torque{};
    double power = 0.0;
    for (size_t i = 0; i < kWheels; ++i) {
      if (pwm_[i] == 0) {continue;}
      const double v = pwm_[i] / 4095.0 * supply_v_;
      const double current = (v - motor_.Ke[i] * velocity[i]) / motor_.R;
      torque[i] = motor_.Kt * current;
      power += v * current;
    }
    motor_power_ = power;
    return torque;
  }

  /// Fija el PWM a mano (prueba de motores en lazo abierto).
  void setPwm(int pwm) {pwm_.fill(pwm); supply_v_ = MOTOR_NOMINAL_V;}

  uint32_t cycle() const {return cycle_;}
  const float * positions() const {return pos_;}
  const float * velocities() const {return vel_;}
  Twist2D odometry() const {return kinematics_.forward(vel_);}
  const BatteryMonitor & battery() const {return battery_;}
  double motorPower() const {return motor_power_;}  // [W] a la salida del regulador
  const std::array<int, kWheels> & pwm() const {return pwm_;}

  static constexpr double kRadPerCount =
    2.0 * 3.14159265358979323846 / (static_cast<double>(ENCODER_CPR) * GEAR_RATIO);

private:
  MotorParams motor_;
  MecanumKinematics kinematics_{WHEEL_RADIUS, HALF_LENGTH_X, HALF_WIDTH_Y};
  std::array<WheelSpeedController, kWheels> controllers_{
    WheelSpeedController(MOTOR_NOMINAL_V), WheelSpeedController(MOTOR_NOMINAL_V),
    WheelSpeedController(MOTOR_NOMINAL_V), WheelSpeedController(MOTOR_NOMINAL_V)};
  BatteryMonitor battery_{CELL_WARN_V, CELL_CUTOFF_V, CUTOFF_DELAY_MS, BATTERY_ABSENT_V};
  IdleRelease idle_release_{IDLE_RELEASE_MS, IDLE_REF_EPSILON};

  Wheels offset_{};
  std::array<int32_t, kWheels> last_counts_{};
  float ref_[kWheels] = {0, 0, 0, 0};
  float pos_[kWheels] = {0, 0, 0, 0};
  float vel_[kWheels] = {0, 0, 0, 0};
  std::array<int, kWheels> pwm_{};
  float supply_v_ = MOTOR_NOMINAL_V;
  double motor_power_ = 0.0;
  double last_command_s_ = 0.0;
  bool active_ = false;
  uint32_t cycle_ = 0;
};

}  // namespace robot_mecanum_sim
