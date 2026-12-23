// Firmware del robot mecanum para Arduino Due con ros2serial.
//
// Dos modos de mando; obedece a la última consigna recibida:
//   - wheel_cmd (std_msgs/Float32MultiArray, 4 velocidades de rueda en rad/s): modo ros2_control.
//   - cmd_vel   (geometry_msgs/Twist): modo autónomo, la cinemática inversa se hace aquí.
// Publica wheel_state, odom_twist y battery_state. Ver docs/arquitectura.md.

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MotorShield.h>
#include <Encoder.h>

#include <ros.h>
#include <std_msgs/msg/float32_multi_array.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <sensor_msgs/msg/battery_state.hpp>

#include "config.h"
#include "ina226.h"
#include <kinematics.h>
#include <wheel_controller.h>
#include <battery_monitor.h>
#include <idle_release.h>

// ---------------------------------------------------------------- Hardware
Adafruit_MotorShield shield;
Adafruit_DCMotor* motors[4];
Encoder encoders[4] = {
    Encoder(ENCODER_PINS[0][0], ENCODER_PINS[0][1]), Encoder(ENCODER_PINS[1][0], ENCODER_PINS[1][1]),
    Encoder(ENCODER_PINS[2][0], ENCODER_PINS[2][1]), Encoder(ENCODER_PINS[3][0], ENCODER_PINS[3][1])};
// Motor Shield V2 en Wire1 (SDA1/SCL1); INA226 en Wire (pines 20 SDA, 21 SCL).
Ina226 ina226(&Wire, INA226_ADDRESS, INA226_SHUNT_OHM);
bool ina_ok = false;

// ---------------------------------------------------------------- Control
const float RAD_PER_COUNT = 2.0f * PI / (ENCODER_CPR * GEAR_RATIO);
const float CONTROL_PERIOD_S = CONTROL_PERIOD_US * 1e-6f;

MecanumKinematics kinematics(WHEEL_RADIUS, HALF_LENGTH_X, HALF_WIDTH_Y);
WheelSpeedController controllers[4] = {WheelSpeedController(MOTOR_NOMINAL_V), WheelSpeedController(MOTOR_NOMINAL_V),
                                       WheelSpeedController(MOTOR_NOMINAL_V), WheelSpeedController(MOTOR_NOMINAL_V)};
BatteryMonitor battery(CELL_WARN_V, CELL_CUTOFF_V, CUTOFF_DELAY_MS, BATTERY_ABSENT_V);
IdleRelease idle_release(IDLE_RELEASE_MS, IDLE_REF_EPSILON);

int32_t last_counts[4] = {0, 0, 0, 0};
float wheel_pos[4] = {0, 0, 0, 0};  // [rad]
float wheel_vel[4] = {0, 0, 0, 0};  // [rad/s]
float wheel_ref[4] = {0, 0, 0, 0};  // [rad/s]
float battery_current = 0.0f;       // [A], positivo = descarga
unsigned long last_command_ms = 0;
bool command_active = false;

// ---------------------------------------------------------------- ros2serial
ros::NodeHandle nh;

void onWheelCmd(const std_msgs::msg::Float32MultiArray& msg) {
  if (msg.data_length < 4) return;
  for (int i = 0; i < 4; i++) wheel_ref[i] = msg.data[i];
  MecanumKinematics::limit(wheel_ref, MAX_WHEEL_SPEED);
  last_command_ms = millis();
  command_active = true;
}

void onCmdVel(const geometry_msgs::msg::Twist& msg) {
  Twist2D v{static_cast<float>(msg.linear.x), static_cast<float>(msg.linear.y), static_cast<float>(msg.angular.z)};
  kinematics.inverse(v, wheel_ref);
  MecanumKinematics::limit(wheel_ref, MAX_WHEEL_SPEED);
  last_command_ms = millis();
  command_active = true;
}

ros::Subscriber<std_msgs::msg::Float32MultiArray> wheel_cmd_sub("wheel_cmd", &onWheelCmd);
ros::Subscriber<geometry_msgs::msg::Twist> cmd_vel_sub("cmd_vel", &onCmdVel);

float wheel_state_data[8];
std_msgs::msg::Float32MultiArray wheel_state_msg;
ros::Publisher wheel_state_pub("wheel_state", &wheel_state_msg);

geometry_msgs::msg::Twist odom_msg;
ros::Publisher odom_pub("odom_twist", &odom_msg);

float cell_voltages[6];
sensor_msgs::msg::BatteryState battery_msg;
ros::Publisher battery_pub("battery_state", &battery_msg);

// ---------------------------------------------------------------- Funciones
void releaseMotors() {
  for (int i = 0; i < 4; i++) {
    motors[i]->setSpeedFine(0);
    motors[i]->run(RELEASE);
  }
}

void applyMotor(int i, int pwm) {
  pwm *= MOTOR_SIGN[i];
  if (pwm > 0) motors[i]->run(FORWARD);
  else if (pwm < 0) motors[i]->run(BACKWARD);
  else motors[i]->run(RELEASE);
  motors[i]->setSpeedFine(static_cast<uint16_t>(pwm < 0 ? -pwm : pwm));
}

void setPowerEnabled(bool on) {
  if (POWER_ENABLE_PIN >= 0) digitalWrite(POWER_ENABLE_PIN, on ? HIGH : LOW);
}

[[noreturn]] void fatalError() {
  // Sin driver no se puede mover nada: parpadeo rápido indefinido.
  setPowerEnabled(false);
  while (true) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(100);
  }
}

float readBatteryVoltage() { return ina_ok ? ina226.busVoltage() : 0.0f; }

void controlStep() {
  // 1. Encoders: diferencia en enteros para no perder resolución.
  for (int i = 0; i < 4; i++) {
    int32_t counts = ENCODER_SIGN[i] * encoders[i].read();
    int32_t delta = counts - last_counts[i];
    last_counts[i] = counts;
    wheel_pos[i] = counts * RAD_PER_COUNT;
    wheel_vel[i] = delta * RAD_PER_COUNT / CONTROL_PERIOD_S;
  }

  // 2. Watchdog de consignas.
  if (command_active && millis() - last_command_ms > COMMAND_TIMEOUT_MS) {
    command_active = false;
    for (int i = 0; i < 4; i++) wheel_ref[i] = 0.0f;
  }

  // 3. Tensión disponible para los motores.
#if MOTOR_SUPPLY_REGULATED
  const float supply_v = MOTOR_NOMINAL_V;
#else
  const float supply_v = battery.voltage() > BATTERY_ABSENT_V ? battery.voltage() : MOTOR_NOMINAL_V;
#endif

  // 4. Lazos de velocidad. En reposo se sueltan los motores para que no suenen.
  const bool idle = idle_release.update(wheel_ref, millis());
  if (!battery.motorsAllowed() || !command_active || idle) {
    for (int i = 0; i < 4; i++) controllers[i].reset();
    releaseMotors();
    return;
  }
  for (int i = 0; i < 4; i++) {
    float u = controllers[i].update(wheel_ref[i], wheel_vel[i], supply_v);
    applyMotor(i, voltageToPwm(u, supply_v));
  }
}

void publishWheelState() {
  for (int i = 0; i < 4; i++) {
    wheel_state_data[i] = wheel_pos[i];
    wheel_state_data[4 + i] = wheel_vel[i];
  }
  wheel_state_pub.publish(&wheel_state_msg);
}

void publishOdom() {
  Twist2D v = kinematics.forward(wheel_vel);
  odom_msg.linear.x = v.vx;
  odom_msg.linear.y = v.vy;
  odom_msg.angular.z = v.wz;
  odom_pub.publish(&odom_msg);
}

void publishBattery() {
  ros::Time t = nh.now();
  battery_msg.header.stamp.sec = t.sec;
  battery_msg.header.stamp.nanosec = t.nsec;
  battery_msg.voltage = battery.voltage();
  battery_msg.current = -battery_current;  // convención ROS: negativo al descargar
  battery_msg.percentage = battery.percentage();
  battery_msg.present = battery.state() != BatteryMonitor::State::ABSENT;
  battery_msg.cell_voltage_length = battery.cells();
  for (int i = 0; i < battery.cells(); i++) cell_voltages[i] = battery.cellVoltage();
  switch (battery.state()) {
    case BatteryMonitor::State::CUTOFF:
      battery_msg.power_supply_health = sensor_msgs::msg::BatteryState::POWER_SUPPLY_HEALTH_DEAD;
      break;
    case BatteryMonitor::State::ABSENT:
      battery_msg.power_supply_health = sensor_msgs::msg::BatteryState::POWER_SUPPLY_HEALTH_UNKNOWN;
      break;
    default:
      battery_msg.power_supply_health = sensor_msgs::msg::BatteryState::POWER_SUPPLY_HEALTH_GOOD;
  }
  battery_pub.publish(&battery_msg);
  if (battery.state() == BatteryMonitor::State::WARNING) nh.logwarn("Bateria baja");
  if (battery.state() == BatteryMonitor::State::CUTOFF) nh.logerror("Corte por bateria: motores desactivados");
}

// ---------------------------------------------------------------- setup / loop
void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  if (POWER_ENABLE_PIN >= 0) pinMode(POWER_ENABLE_PIN, OUTPUT);
  setPowerEnabled(true);

  Wire1.begin();
  Wire.begin();
  if (!shield.begin(1600, &Wire1)) fatalError();
  for (int i = 0; i < 4; i++) motors[i] = shield.getMotor(MOTOR_CHANNEL[i]);
  releaseMotors();

  ina_ok = ina226.begin();
  delay(200);  // tensión en reposo, antes de mover nada
  battery.begin(readBatteryVoltage());

  wheel_state_msg.data = wheel_state_data;
  wheel_state_msg.data_length = 8;
  battery_msg.cell_voltage = cell_voltages;
  battery_msg.power_supply_technology = sensor_msgs::msg::BatteryState::POWER_SUPPLY_TECHNOLOGY_LIPO;
  battery_msg.power_supply_status = sensor_msgs::msg::BatteryState::POWER_SUPPLY_STATUS_DISCHARGING;
  battery_msg.temperature = NAN;
  battery_msg.charge = NAN;
  battery_msg.capacity = NAN;
  battery_msg.design_capacity = NAN;
  battery_msg.header.frame_id = "base_link";

  // En el Due el constructor por defecto elige Serial1 (porque define USBCON): forzar el puerto de programación.
  nh.getHardware()->setPort(&Serial);
  nh.getHardware()->setBaud(SERIAL_BAUD);
  nh.initNode();
  nh.subscribe(wheel_cmd_sub);
  nh.subscribe(cmd_vel_sub);
  nh.advertise(wheel_state_pub);
  nh.advertise(odom_pub);
  nh.advertise(battery_pub);
}

void loop() {
  static unsigned long next_control_us = micros();
  static uint32_t cycle = 0;

  if (static_cast<long>(micros() - next_control_us) >= 0) {
    next_control_us += CONTROL_PERIOD_US;
    controlStep();
    cycle++;

    if (cycle % 4 == 0 && ina_ok) {  // 10 Hz
      battery.update(readBatteryVoltage(), millis());
      battery_current = ina226.current();
      if (battery.state() == BatteryMonitor::State::CUTOFF) {
        releaseMotors();
        setPowerEnabled(false);
      }
    }

    if (nh.connected()) {
      publishWheelState();                 // 40 Hz
      if (cycle % 2 == 0) publishOdom();   // 20 Hz
      if (cycle % 40 == 0) publishBattery();  // 1 Hz
    } else {
      // Sin conexión con el PC no hay consignas: el watchdog ya para los motores.
      digitalWrite(LED_PIN, (millis() / 500) % 2);
    }
  }

  nh.spinOnce();  // no bloqueante
}
