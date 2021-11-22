#include <Wire.h>
#include <DFRobot_INA219.h>

/* Battery Sensor */
DFRobot_INA219_IIC * ina219;
float DFRobot_INA219_Reading_mA = 1000;
float DFRobot_INA219_ExtMeter_Reading_mA = 1000;

#include <Adafruit_MotorShield.h>
#include <Encoder.h>

const uint8_t  M1_Enc_A_Pin = 49;
const uint8_t  M1_Enc_B_Pin = 48;

Adafruit_MotorShield * AFMS;
Adafruit_DCMotor * M1_Motor;
Encoder * M1_Enc;
long M1_newPosition;
long M1_lastPosition;
long M1_increment;
float M1_ref_ang_vel;
float M1_ang_vel; // Angular Velocity

unsigned long t_next;
unsigned long t_read;
unsigned long t_test = 2000; // segundos
unsigned long t_reading = 1;
unsigned long t_velocity;
unsigned long t_encoder = 50;

const float PERIOD_ms = 50.0f;
const float PERIOD_s = PERIOD_ms / 1000.0f;
const float PERIOD_us = PERIOD_ms * 1000.0f;

/* Motor constants */
const float MOTOR_GEAR_RATIO = 70.0f;
const float ENCODER_CPR = 64.0f;
const float RADS_CONST = -1*((2.0f * PI) / (MOTOR_GEAR_RATIO * ENCODER_CPR * PERIOD_s));

float M1_control_speed;
uint16_t M1_control_speed_u;

void setup() {
  Serial.begin(115200);

  AFMS = new Adafruit_MotorShield();
  AFMS->begin();

  ina219 = new DFRobot_INA219_IIC(&Wire1, INA219_I2C_ADDRESS4);
  ina219->begin();
  ina219->linearCalibrate(DFRobot_INA219_Reading_mA, DFRobot_INA219_ExtMeter_Reading_mA);

  M1_Motor = AFMS->getMotor(1);
  M1_Motor->setSpeed(0);
  M1_Enc = new Encoder(M1_Enc_A_Pin, M1_Enc_B_Pin);

  t_next = millis();
  t_read = t_next;
  t_velocity = t_next;
}

void loop() {
  M1_control_speed = 0;
  M1_control_speed_u = (uint16_t) abs(M1_control_speed);
  if (M1_control_speed > 0) M1_Motor->run(FORWARD);
  else if (M1_control_speed < 0) M1_Motor->run(BACKWARD);
  else M1_Motor->run(FORWARD);
  M1_Motor->setSpeed(M1_control_speed_u); // motor half-speed "forward"

  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while (t_next > millis()) {
    while (t_read > millis());
    if (t_velocity <= millis()) {
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print("0");
    Serial.print(",");
    Serial.print(ina219->getCurrent_mA());
    Serial.print(",");
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }

  M1_control_speed = -4095;
  M1_control_speed_u = (uint16_t) abs(M1_control_speed);
  if (M1_control_speed > 0) M1_Motor->run(FORWARD);
  else if (M1_control_speed < 0) M1_Motor->run(BACKWARD);
  else M1_Motor->run(FORWARD);
  M1_Motor->setSpeed(M1_control_speed_u); // motor half-speed "forward"

  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while (t_next > millis()) {
    while (t_read > millis());
    if (t_velocity <= millis()) {
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print("-1");
    Serial.print(",");
    Serial.print(ina219->getCurrent_mA());
    Serial.print(",");
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }

  M1_control_speed = 0;
  M1_control_speed_u = (uint16_t) abs(M1_control_speed);
  if (M1_control_speed > 0) M1_Motor->run(FORWARD);
  else if (M1_control_speed < 0) M1_Motor->run(BACKWARD);
  else M1_Motor->run(FORWARD);
  M1_Motor->setSpeed(M1_control_speed_u); // motor half-speed "forward"

  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while (t_next > millis()) {
    while (t_read > millis());
    if (t_velocity <= millis()) {
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print("0");
    Serial.print(",");
    Serial.print(ina219->getCurrent_mA());
    Serial.print(",");
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }

  M1_control_speed = 4095;
  M1_control_speed_u = (uint16_t) abs(M1_control_speed);
  if (M1_control_speed > 0) M1_Motor->run(FORWARD);
  else if (M1_control_speed < 0) M1_Motor->run(BACKWARD);
  else M1_Motor->run(FORWARD);
  M1_Motor->setSpeed(M1_control_speed_u); // motor half-speed "forward"

  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while (t_next > millis()) {
    while (t_read > millis());
    if (t_velocity <= millis()) {
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print("1");
    Serial.print(",");
    Serial.print(ina219->getCurrent_mA());
    Serial.print(",");
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }
}
