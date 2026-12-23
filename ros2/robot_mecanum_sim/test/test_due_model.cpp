// El Due simulado con las ruedas en el aire, comparado con lo medido en el robot el 21 dic 2026.
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>

#include "robot_mecanum_sim/due_model.hpp"

using robot_mecanum_sim::DueModel;
using robot_mecanum_sim::kWheels;
using robot_mecanum_sim::Wheels;

namespace
{
constexpr double kDt = 0.005;      // paso de MVSim
constexpr double kBattery = 15.2;  // 4S
const Wheels kInertia{0.00803, 0.00819, 0.00816, 0.00798};  // [kg·m²]
const Wheels kCoulomb{0.090, 0.133, 0.097, 0.086};          // [N·m]

// Robot levantado: cada rueda solo mueve su inercia y el rozamiento de la reductora.
struct RaisedRobot
{
  DueModel due;
  Wheels pos{}, vel{};
  double t = 0.0;
  int k = 0;
  bool closed_loop = true;

  RaisedRobot() {due.begin(pos, kBattery);}

  void step(double battery = kBattery)
  {
    if (closed_loop && k % 5 == 0) {due.controlStep(pos, battery, t);}
    const Wheels torque = due.motorTorque(vel);
    for (size_t i = 0; i < kWheels; ++i) {
      const double free = vel[i] + torque[i] / kInertia[i] * kDt;
      const double brake = kCoulomb[i] / kInertia[i] * kDt;
      vel[i] = std::abs(free) <= brake ? 0.0 : free - std::copysign(brake, free);
      pos[i] += vel[i] * kDt;
    }
    t += kDt;
    ++k;
  }
};
}  // namespace

// Medido: al 30 % de PWM cada rueda da ~3000 cuentas/s. El modelo da 2700-2900: la que más se aleja es FR (-11 %),
// a la que la identificación le dio más rozamiento (0,133 N·m).
TEST(DueModel, OpenLoop30PercentMatchesRobot)
{
  RaisedRobot robot;
  robot.closed_loop = false;
  robot.due.setPwm(static_cast<int>(0.3 * 4095));
  while (robot.t < 2.0) {robot.step();}
  for (double w : robot.vel) {EXPECT_NEAR(w / DueModel::kRadPerCount, 3000.0, 0.15 * 3000.0);}
}

// Medido: el lazo llega a 3 rad/s en unos 2 s.
TEST(DueModel, WheelLoopReachesReference)
{
  RaisedRobot robot;
  Wheels at_half{};
  while (robot.t < 4.0) {
    robot.due.onWheelCmd({3.0F, 3.0F, 3.0F, 3.0F}, robot.t);
    robot.step();
    if (robot.t < 0.5) {at_half = robot.vel;}
    if (robot.t > 2.5) {
      for (double w : robot.vel) {EXPECT_NEAR(w, 3.0, 0.15) << "t = " << robot.t;}
    }
  }
  for (double w : at_half) {EXPECT_LT(w, 0.8 * 3.0);}  // el lazo del firmware es lento
}

// Medido: cmd_vel de 0,1 m/s da odom_twist de 0,099 m/s.
TEST(DueModel, CmdVelOdometry)
{
  RaisedRobot robot;
  double sum = 0.0;
  int n = 0;
  while (robot.t < 5.0) {
    robot.due.onCmdVel({0.1F, 0.0F, 0.0F}, robot.t);
    robot.step();
    if (robot.t > 3.0) {sum += robot.due.odometry().vx; ++n;}
  }
  EXPECT_NEAR(sum / n, 0.1, 0.002);
}

TEST(DueModel, WatchdogReleasesMotors)
{
  RaisedRobot robot;
  while (robot.t < 2.0) {
    robot.due.onWheelCmd({3.0F, 3.0F, 3.0F, 3.0F}, robot.t);
    robot.step();
  }
  while (robot.t < 2.45) {robot.step();}
  EXPECT_NE(robot.due.pwm()[0], 0);
  while (robot.t < 2.60) {robot.step();}
  for (int pwm : robot.due.pwm()) {EXPECT_EQ(pwm, 0);}
  for (double torque : robot.due.motorTorque(robot.vel)) {EXPECT_EQ(torque, 0.0);}
}

// ros2_control sigue mandando ceros con el robot parado: el watchdog no salta y el motor sonaría.
TEST(DueModel, ZeroReferenceReleasesMotorsAndNewReferenceReactivates)
{
  RaisedRobot robot;
  while (robot.t < 2.0) {
    robot.due.onWheelCmd({3.0F, 3.0F, 3.0F, 3.0F}, robot.t);
    robot.step();
  }
  const double release = 2.0 + IDLE_RELEASE_MS * 1e-3;
  bool driven_at_zero = false;
  while (robot.t < release + 2.0) {
    robot.due.onWheelCmd({0.0F, 0.0F, 0.0F, 0.0F}, robot.t);
    robot.step();
    if (robot.t > release - 0.1 && robot.t < release - 0.03) {driven_at_zero |= robot.due.pwm()[0] != 0;}
    if (robot.t > release + 0.05) {
      for (int pwm : robot.due.pwm()) {ASSERT_EQ(pwm, 0) << "t = " << robot.t;}
    }
  }
  EXPECT_TRUE(driven_at_zero);  // sin el reposo quedaba PWM con la rueda parada
  const double restart = robot.t;
  while (robot.t < restart + 0.03) {
    robot.due.onWheelCmd({3.0F, 3.0F, 3.0F, 3.0F}, robot.t);
    robot.step();
  }
  for (int pwm : robot.due.pwm()) {EXPECT_GT(pwm, 0);}
}

TEST(DueModel, BatteryCutoffStopsMotors)
{
  RaisedRobot robot;
  while (robot.t < 6.0) {
    robot.due.onWheelCmd({3.0F, 3.0F, 3.0F, 3.0F}, robot.t);
    robot.step(robot.t < 1.0 ? kBattery : 4 * 3.2);
  }
  EXPECT_EQ(robot.due.battery().state(), BatteryMonitor::State::CUTOFF);
  for (int pwm : robot.due.pwm()) {EXPECT_EQ(pwm, 0);}
}
