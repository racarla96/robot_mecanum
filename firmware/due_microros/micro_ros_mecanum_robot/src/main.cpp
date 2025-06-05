#include <Arduino.h>
#include <Adafruit_MotorShield.h>

Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *M1 = AFMS.getMotor(1);
Adafruit_DCMotor *M2 = AFMS.getMotor(2);
Adafruit_DCMotor *M3 = AFMS.getMotor(3);
Adafruit_DCMotor *M4 = AFMS.getMotor(4);

float battery_voltage = 12.0; // [V] Nominal voltage in volts

void setMotorsSpeed(int16_t U1, int16_t U2, int16_t U3, int16_t U4);

void setup() {

  Wire1.begin();
  if(!AFMS.begin(freq, &Wire1)) {
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1); // Halt if the shield is not found
  }

}

int16_t count = 0;
void loop() {

  // Set the motor speeds based on the count
  int16_t U1 = 0, U2 = 0, U3 = 0, U4 = 0;
  setMotorsSpeed(U1, count, U3, U4);

  if(count < 300) count = 0;

  count++;
  delay(1000); // Delay for 1 second
}

void setMotorsSpeed(int16_t U1, int16_t U2, int16_t U3, int16_t U4) {
  if (U1 > 0) M1->run(BACKWARD);
  else if (U1 < 0) {
      M1->run(FORWARD);
      U1 = fabs(U1);
  } else M1->run(RELEASE);
  if (U1 > 4095) U1 = 4095;

  if (U2 > 0) M2->run(FORWARD);
  else if (U2 < 0) {
      M2->run(BACKWARD);
      U2 = fabs(U2);
  } else M2->run(RELEASE);
  if (U2 > 4095) U2 = 4095;

  if (U3 > 0) M3->run(FORWARD);
  else if (U3 < 0) {
      M3->run(BACKWARD);
      U3 = fabs(U3);
  } else M3->run(RELEASE);
  if (U3 > 4095) U3 = 4095;

  if (U4 > 0) M4->run(FORWARD);
  else if (U4 < 0) {
      M4->run(BACKWARD);
      U4 = fabs(U4);
  } else M4->run(RELEASE);
  if (U4 > 4095) U4 = 4095;

  M1->setSpeedFine((uint16_t) U1); // 0 (full off) to 4095 (full on)
  M2->setSpeedFine((uint16_t) U2); // 0 (full off) to 4095 (full on)
  M3->setSpeedFine((uint16_t) U3); // 0 (full off) to 4095 (full on)
  M4->setSpeedFine((uint16_t) U4); // 0 (full off) to 4095 (full on)
}