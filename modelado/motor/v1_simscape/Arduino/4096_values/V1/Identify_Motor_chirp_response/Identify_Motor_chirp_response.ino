#define BaudrateBase 115200

#define SerialDebug Serial
#define SerialDebugBaudrate BaudrateBase
#define DEBUG

/*************
 * LIBRARIES *
 *************/
#include <Encoder.h> 
#include <Wire.h>

#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield(); 

#define CPR 64.0f
#define GEAR_RATIO 70.0f
#define CPR2RADS (2*PI)/(CPR*GEAR_RATIO)
/* MOTOR 1 */
//Encoder Enc(48, 49);
//Adafruit_DCMotor *Motor = AFMS.getMotor(1);
/* MOTOR 2 */
//Encoder Enc(50, 51);
//Adafruit_DCMotor *Motor = AFMS.getMotor(2);
/* MOTOR 3 */
//Encoder Enc(26, 27);
//Adafruit_DCMotor *Motor = AFMS.getMotor(3);
/* MOTOR 4 */
Encoder Enc(24, 25);
Adafruit_DCMotor *Motor = AFMS.getMotor(4);
int16_t U;
int16_t U_MIN = -4096;
int16_t U_MAX = 4096;
float U_MAXf = 4096/2;
long encoder_position;
float revolute_position;
float revolute_position_last;
float revolute_velocity;

// Based clock in miliseconds (ms)
unsigned long tclock;

unsigned long tbase;
unsigned long tbase_period = 50; // 20 Hz
float _dT = 0.05;

// CHIRP SIGNAL
// Fi = 0 Hz // Initial frequency
// Ff = 10 Hz // Final frequency
// Final frequency -> 5 times 
// the period of sampling time

// c = (Ff - Fi)/Te
// Te -> Experiment time

// Sinusoidal linear chirp
// x(t) = U_MAX * (sin(2 * pi * ((c/2)*t^2 + fi*t)))

float Ff = 5; // Hz
float w = 2*PI*Ff;
float Te = 120; // segundos
float c = PI * Ff / Te;
float sine;
float t; // Seconds
unsigned long ti; // ms
unsigned long tf; // ms

void setup() {
#if defined(DEBUG)
  SerialDebug.begin(SerialDebugBaudrate);
  while (!SerialDebug) ;
#endif

  AFMS.begin();  // create with the default frequency 1.6KHz
  Motor->run(FORWARD);

  tclock = millis();
  tbase = tclock + tbase_period;
  ti = tbase;
  tf = ti + Te * 1000.0f;  
}

void loop() {
  tclock = millis();
  if (tclock > tbase) {

    t = ((float)(tbase - ti)) / 1000.0f;

    if(tbase < tf) {
      sine = ((float) sin( c * t * t));
      U = ((int16_t)(U_MAXf * sine)) + U_MAXf;  
    } else {
      sine = ((float) sin( w * t));
      U = ((int16_t)(U_MAXf * sine)) + U_MAXf;  
    }

    if (U < U_MIN) U = U_MIN;
    if (U > U_MAX) U = U_MAX;
    
    Motor->setSpeed((uint16_t) U);

    if (U < 0) U = 0;
    if (U > U_MAX) U = U_MAX;

    encoder_position = Enc.read();
    revolute_position_last = revolute_position;
    revolute_position = ((float) encoder_position) * CPR2RADS;
    revolute_velocity = (revolute_position_last - revolute_position) / _dT;

#if defined(DEBUG)
    SerialDebug.print(tbase);
    SerialDebug.print(",");
    SerialDebug.print(U);
    SerialDebug.print(",");
    SerialDebug.print(revolute_velocity);

//    SerialDebug.print(U/4096.0f);
//    SerialDebug.print(",");
//    SerialDebug.print(revolute_velocity/16.0f);
    
    SerialDebug.println();
#endif
    tbase = tbase + tbase_period;    
  }
}
