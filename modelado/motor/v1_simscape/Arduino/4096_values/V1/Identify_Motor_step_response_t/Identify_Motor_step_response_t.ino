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
Encoder Enc(48, 49);
Adafruit_DCMotor *Motor1 = AFMS.getMotor(1);
/* MOTOR 2 */
//Encoder Enc(50, 51);
Adafruit_DCMotor *Motor2 = AFMS.getMotor(2);
/* MOTOR 3 */
//Encoder Enc(26, 27);
Adafruit_DCMotor *Motor3 = AFMS.getMotor(3);
/* MOTOR 4 */
//Encoder Enc(24, 25);
Adafruit_DCMotor *Motor4 = AFMS.getMotor(4);
int16_t U;
int16_t U_MIN = -4096;
int16_t U_MAX = 4096;
long encoder_position;
float revolute_position;
float revolute_position_last;
float revolute_velocity;

// Based clock in miliseconds (ms)
unsigned long tclock;

unsigned long tbase;
unsigned long tbase_period = 50;
float _dT = 0.05;

unsigned long t1;
unsigned long t1_period = 200;

void setup() {
#if defined(DEBUG)
  SerialDebug.begin(SerialDebugBaudrate);
  while (!SerialDebug) ;
#endif
  
  AFMS.begin();  // create with the default frequency 1.6KHz

  Motor1->run(FORWARD);
  Motor2->run(RELEASE);
  Motor3->run(RELEASE);
  Motor4->run(RELEASE);

  tclock = millis();
  tbase = tclock + tbase_period;
  t1 = tclock + t1_period * 20;
}

void loop() {
  tclock = millis();
  if (tclock > tbase) {
    
//    encoder_position = Enc.read();
//    revolute_position_last = revolute_position;
//    revolute_position = ((float) encoder_position) * CPR2RADS;
//    revolute_velocity = (revolute_position_last - revolute_position) / _dT;

    if (U < 0) U = 0;
    if (U > U_MAX) U = U_MAX;
    
    Motor1->setSpeed((uint16_t) U);
    Motor2->setSpeed((uint16_t) U);
    Motor3->setSpeed((uint16_t) U);
    Motor4->setSpeed((uint16_t) U);


    if(tclock > t1){
      U = 4096;
      t1 = t1 + t1_period;    
    }

    if (U < 0) U = 0;
    if (U > U_MAX) U = U_MAX;

#if defined(DEBUG)
    SerialDebug.print(tclock);
    SerialDebug.print(",");
    SerialDebug.print(U);
//    SerialDebug.print(",");
//    SerialDebug.print(revolute_velocity);
    SerialDebug.println();
#endif
    tbase = tbase + tbase_period;    
  }
}
