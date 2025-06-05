#include <Arduino.h>
#include <Adafruit_MotorShield.h>
#include <Encoder.h>

/* MICROROS */

#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rcl/error_handling.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <geometry_msgs/msg/twist.h>

/* MICROROS */

// --- Definición del sistema discreto ---
class DiscreteSystem {
public:
    float a;
    float b0;
    float b1;

    float y_prev;
    float u_prev;

    DiscreteSystem(float a_, float b0_, float b1_ = 0.0)
        : a(a_), b0(b0_), b1(b1_), y_prev(0.0), u_prev(0.0) {}

    float update(float u) {
        float y = a * y_prev + b0 * u + b1 * u_prev;
        y_prev = y;
        u_prev = u;
        return y;
    }

    void reset() {
        y_prev = 0.0;
        u_prev = 0.0;
    }
};

// --- Motor con dos entradas: error (e) y u_real ---
struct MotorControl {
    DiscreteSystem blockEd;  // M_tfEd: respuesta al error
    DiscreteSystem blockAd;  // M_tfAd: respuesta al valor real

    MotorControl()
        : blockEd(0.9512, 0.1, -0.06586),
          blockAd(0.9512, 0.04877) {}

    float process(float e_k, float u_real_k) {
        return blockEd.update(e_k) + blockAd.update(u_real_k);
    }

    void reset() {
        blockEd.reset();
        blockAd.reset();
    }
};

class DerivadaDiscreta {
private:
    float Ts;
    float x_prev;

public:
    DerivadaDiscreta(float Ts_) : Ts(Ts_), x_prev(0.0) {}

    float update(float x) {
        float y = (x - x_prev) / Ts;
        x_prev = x;
        return y;
    }

    void reset() {
        x_prev = 0.0;
    }
};


const float DRV_GAIN = 4096; // Step resolution of the motor driver
const float CPR = 64.0; // Counts per revolution for the encoder
const float GR = 70.0; // Gear box ratio
const float counts_to_rads = (2.0 * PI)/(CPR*GR); // [rad/count] Conversion factor from counts to radians
const float T = 0.025; // [s] Sample time in seconds

float battery_voltage = 12.0; // [V] Nominal voltage in volts

// LECTURAS DE LOS ENCODERS
volatile float delta_counts[4] = {0.0, 0.0, 0.0, 0.0}; // Delta counts for each motor
volatile float w_real[4] = {0.0, 0.0, 0.0, 0.0}; // Delta speed in radians per second
Encoder encoders[4] = {
  Encoder(5, 4), // Motor 1
  Encoder(3, 2), // Motor 2
  Encoder(9, 8), // Motor 3
  Encoder(7, 6)  // Motor 4
};
DerivadaDiscreta derivadas[4] = {
    DerivadaDiscreta(T),
    DerivadaDiscreta(T),
    DerivadaDiscreta(T),
    DerivadaDiscreta(T)
};

volatile int16_t u_motor[4] = {0, 0, 0, 0}; // Normalized control signal for each motor
volatile float u_real[4] = {0.0, 0.0, 0.0, 0.0}; // Real control signal for each motor
volatile float w_ref[4] = {0.0, 0.0, 0.0, 0.0}; // Reference speed in radians per second
volatile float e_k[4] = {0.0, 0.0, 0.0, 0.0}; // Error between reference and real speed
MotorControl motores[4];

Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *M1 = AFMS.getMotor(1);
Adafruit_DCMotor *M2 = AFMS.getMotor(2);
Adafruit_DCMotor *M3 = AFMS.getMotor(3);
Adafruit_DCMotor *M4 = AFMS.getMotor(4);

void setMotorsSpeed(int16_t U1, int16_t U2, int16_t U3, int16_t U4);

/* MICROROS */

const float Lx = 0.15; // [m] Distance between the center of the robot and the wheels for the x-axis
const float Ly = 0.15; // [m] Distance between the center of the robot and the wheels for the y-axis
const float R  = 0.05; // [m] Radius of the wheels

rcl_publisher_t publisher;
geometry_msgs__msg__Twist msgout_;
rcl_subscription_t subscriber;
geometry_msgs__msg__Twist msgin_;
rclc_executor_t executor;
rcl_allocator_t allocator;
rclc_support_t support;
rcl_node_t node;
rcl_timer_t timer;

#define LED_PIN 13

#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}

void error_loop(){
  while(1){
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(100);
  }
}

//twist message cb
void subscription_callback(const void *msgin) {
  const geometry_msgs__msg__Twist * msgin_ = (const geometry_msgs__msg__Twist *)msgin;

  // Inverse kinematics for mecanum robot
  w_ref[0] = (msgin_->linear.x - msgin_->linear.y - (Lx + Ly) * msgin_->angular.z) / R; // Motor 1
  w_ref[1] = (msgin_->linear.x + msgin_->linear.y + (Lx + Ly) * msgin_->angular.z) / R; // Motor 2
  w_ref[2] = (msgin_->linear.x + msgin_->linear.y - (Lx + Ly) * msgin_->angular.z) / R; // Motor 3
  w_ref[3] = (msgin_->linear.x - msgin_->linear.y + (Lx + Ly) * msgin_->angular.z) / R; // Motor 4
}

void timer_callback(rcl_timer_t * timer, int64_t last_call_time)
{  
  RCLC_UNUSED(last_call_time);
  if (timer != NULL) {
    // Direct kinematics for mecanum robot
    msgout_.linear.x = (w_real[0] + w_real[1] + w_real[2] + w_real[3]) * (R/4.0);
    msgout_.linear.y = (-w_real[0] + w_real[1] + w_real[2] - w_real[3]) * (R/4.0);
    msgout_.angular.z = (-w_real[0] + w_real[1] - w_real[2] + w_real[3]) * (R/(4.0*(Lx + Ly)));
    RCSOFTCHECK(rcl_publish(&publisher, &msgout_, NULL));
  }
}

/* MICROROS */

unsigned long now = 0; // Current time in milliseconds
unsigned long lastTime = 0; // Start time in milliseconds
unsigned long nextTime = 25; // Next time to update in milliseconds
void setup() {

  Serial.begin(115200);
  set_microros_serial_transports(Serial);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);  

  Wire1.begin();
  if(!AFMS.begin(1600, &Wire1)) {
    error_loop(); // Halt if the shield is not found
    while (1); // Halt if the shield is not found
  }
  
  delay(2000);

  allocator = rcl_get_default_allocator();

   //create init_options
  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));

  // create node
  RCCHECK(rclc_node_init_default(&node, "micro_ros_arduino_node", "", &support));

  // create subscriber
  RCCHECK(rclc_subscription_init_default(
    &subscriber,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist),
    "micro_ros_arduino_twist_subscriber"));

  // create publisher
  RCCHECK(rclc_publisher_init_default(
    &publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist),
    "micro_ros_arduino_twist_publisher"));

  const unsigned int timer_timeout = nextTime;
  RCCHECK(rclc_timer_init_default(
    &timer,
    &support,
    RCL_MS_TO_NS(timer_timeout),
    timer_callback));

  // create executor
  // total number of handles = #subscriptions + #timers
  unsigned int num_handles = 1 + 1;
  RCCHECK(rclc_executor_init(&executor, &support.context, num_handles, &allocator));
  RCCHECK(rclc_executor_add_subscription(&executor, &subscriber, &msgin_, &subscription_callback, ON_NEW_DATA));
  RCCHECK(rclc_executor_add_timer(&executor, &timer));

  now = millis();
  lastTime = now + nextTime; // Initialize lastTime to the current time plus the next update interval
}

void loop() {

  if (millis() >= lastTime) {
    lastTime += nextTime;

    // Leemos las posiciones actuales de los encoders
    for(int i = 0; i < 4; i++) {
      delta_counts[i] = derivadas[i].update((float) -encoders[i].read());
      w_real[i] = delta_counts[i] * counts_to_rads;
    }

    for(int i = 0; i < 4; i++) {
      // Calculamos el error entre la velocidad de referencia y la velocidad real
      e_k[i] = w_ref[i] - w_real[i];

      // Procesamos el error y la velocidad real a través del controlador del motor
      u_real[i] = motores[i].process(e_k[i], u_real[i]);

      // Normalizamos la señal de control al rango del controlador del motor
      u_real[i] = constrain(u_real[i], -battery_voltage, battery_voltage);

      // Convertimos la salida del controlador a una señal de control para el motor
      u_motor[i] = (int16_t)(u_real[i] * DRV_GAIN / battery_voltage);
    }

    setMotorsSpeed(u_motor[0], u_motor[1], u_motor[2], u_motor[3]);
  }

  RCCHECK(rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100)));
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