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
Encoder Enc_M1(48, 49);
Adafruit_DCMotor *Motor_M1 = AFMS.getMotor(1);
int16_t U;
int16_t U_MIN = -4095;
int16_t U_MAX = 4095;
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

  Motor_M1->run(FORWARD);

  tclock = millis();
  tbase = tclock + tbase_period;
  t1 = tclock + t1_period * 4;
}

void loop() {
  tclock = millis();
  if (tclock > tbase) {
    
    encoder_position = Enc_M1.read();
    revolute_position_last = revolute_position;
    revolute_position = ((float) encoder_position) * CPR2RADS;
    revolute_velocity = (revolute_position_last - revolute_position) / _dT;

    if (U < U_MIN) U = U_MIN;
    if (U > U_MAX) U = U_MAX;
    
    Motor_M1->setSpeed((uint16_t) U);

    if(tclock > t1){
      U = U + 1;
      t1 = t1 + t1_period;    
    }

#if defined(DEBUG)
    SerialDebug.print(tclock);
    SerialDebug.print(";");
    SerialDebug.print(U);
    SerialDebug.print(";");
    SerialDebug.print(revolute_velocity);
    SerialDebug.println();
#endif
    tbase = tbase + tbase_period;    
  }
}
