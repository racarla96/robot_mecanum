/*
 * VNH3SP30 motor driver library - demo for a single motor
 * 
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public 
 * License as published by the Free Software Foundation; either  
 * version 2.1 of the License, or (at your option) any later version.
 *   
 * Created 2 June 2019 Bart Mellink
 * Modified 17 November 2021 Rafael Carbonell
 */
#include <Encoder.h>
#include <VNH3SP30.h>

#include <Wire.h>
#include "DFRobot_INA219.h"

DFRobot_INA219_IIC     ina219(&Wire, 0x45);
float ina219Reading_mA = 1000;
float extMeterReading_mA = 1000;

const uint8_t  M1_Enc_A_Pin = 41;
const uint8_t  M1_Enc_B_Pin = 43;
Encoder * M1_Enc;
long M1_newPosition;
long M1_lastPosition;
long M1_increment;
float M1_ref_ang_vel;
float M1_ang_vel; // Angular Velocity

// motor pins
#define M1_PWM 3    // pwm pin motor (digital output)
#define M1_INA 4    // control pin INA (digital output)
#define M1_INB 5    // control pin INB (digital output)
#define M1_EN -1   // diagnose pins (combined DIAGA/ENA and DIAGB/ENB - digital input)
#define M1_CS A0    // current sense pin (analog input)
VNH3SP30 Motor1;    // define control object for 1 motor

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
const float RADS_CONST = ((2.0f * PI) / (MOTOR_GEAR_RATIO * ENCODER_CPR * PERIOD_s));

void updateVelocity();

void setup() {
  Serial.begin(115200);
  Motor1.begin(M1_PWM, M1_INA, M1_INB, M1_EN, M1_CS);    // Motor 1 object connected through specified pins 
  M1_Enc = new Encoder(M1_Enc_A_Pin, M1_Enc_B_Pin);
  ina219.begin();
  ina219.linearCalibrate(ina219Reading_mA, extMeterReading_mA);   
  t_next = millis();
  t_read = t_next;
  t_velocity = t_next;
}

void loop() {
  Motor1.setSpeed(-2048); // motor half-speed "forward"
  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while(t_next > millis()) { 
    while(t_read > millis());
    if(t_velocity <= millis()){
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print(Motor1.motorCurrent()); 
    Serial.print(","); 
    Serial.print(ina219.getCurrent_mA());
    Serial.print(","); 
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }

  Motor1.setSpeed(0); // motor stop freely
  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while(t_next > millis()) { 
    while(t_read > millis());
    if(t_velocity <= millis()){
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print(Motor1.motorCurrent()); 
    Serial.print(","); 
    Serial.print(ina219.getCurrent_mA());
    Serial.print(","); 
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }
  
  Motor1.setSpeed(2048); // motor half-speed "backward"
  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while(t_next > millis()) { 
    while(t_read > millis());
    if(t_velocity <= millis()){
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print(Motor1.motorCurrent()); 
    Serial.print(","); 
    Serial.print(ina219.getCurrent_mA());
    Serial.print(","); 
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }

  Motor1.brake(2048); // motor brake to 0
  t_next = t_next + t_test;
  t_read = t_read + t_reading;
  while(t_next > millis()) { 
    while(t_read > millis());
    if(t_velocity <= millis()){
      M1_newPosition = M1_Enc->read();
      M1_increment = M1_newPosition - M1_lastPosition;
      M1_ang_vel = M1_increment * RADS_CONST;
      M1_lastPosition = M1_newPosition;
      t_velocity = t_velocity + t_encoder;
    }
    Serial.print(t_read);
    Serial.print(",");
    Serial.print(Motor1.motorCurrent()); 
    Serial.print(","); 
    Serial.print(ina219.getCurrent_mA());
    Serial.print(","); 
    Serial.print(M1_ang_vel);
    Serial.println();
    t_read = t_read + t_reading;
  }

}
