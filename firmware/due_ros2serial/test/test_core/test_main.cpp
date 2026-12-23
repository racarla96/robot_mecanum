// Tests de la lógica del firmware que no depende del hardware. Ejecutar con: pio test -e native
#include <unity.h>
#include <math.h>
#include <kinematics.h>
#include <wheel_controller.h>
#include <battery_monitor.h>
#include <idle_release.h>

void setUp() {}
void tearDown() {}

static MecanumKinematics kin(0.05f, 0.15f, 0.15f);

void test_forward_inverts_inverse() {
  Twist2D cases[] = {{0.2f, 0, 0}, {0, 0.2f, 0}, {0, 0, 1.0f}, {0.1f, -0.15f, 0.7f}};
  for (auto& v : cases) {
    float w[4];
    kin.inverse(v, w);
    Twist2D back = kin.forward(w);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, v.vx, back.vx);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, v.vy, back.vy);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, v.wz, back.wz);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, MecanumKinematics::slipResidual(w));
  }
}

void test_inverse_signs() {
  float w[4];
  kin.inverse({0, 0.1f, 0}, w);  // lateral a la izquierda: FL y RR hacia atrás
  TEST_ASSERT_TRUE(w[0] < 0 && w[1] > 0 && w[2] > 0 && w[3] < 0);
  kin.inverse({0, 0, 1.0f}, w);  // giro antihorario: ruedas izquierdas atrás
  TEST_ASSERT_TRUE(w[0] < 0 && w[1] > 0 && w[2] < 0 && w[3] > 0);
}

void test_limit_keeps_direction() {
  float w[4] = {20, -10, 5, 0};
  MecanumKinematics::limit(w, 16);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 16.0f, w[0]);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, -8.0f, w[1]);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 4.0f, w[2]);
}

void test_controller_saturates_and_converges_sign() {
  WheelSpeedController c(12.0f);
  float u = 0;
  for (int k = 0; k < 200; k++) u = c.update(10.0f, 0.0f, 7.4f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 7.4f, u);  // saturado a la tensión disponible
  c.reset();
  u = c.update(-5.0f, 0.0f, 12.0f);
  TEST_ASSERT_TRUE(u < 0);
}

void test_controller_closed_loop_with_first_order_plant() {
  // Planta aproximada: w[k+1] = a w[k] + b u[k]; ganancia estática 150 rpm/12 V.
  const float a = expf(-0.025f / 0.08f), k = 15.7f / 12.0f, b = k * (1 - a);
  WheelSpeedController c(12.0f);
  float w = 0;
  for (int i = 0; i < 400; i++) w = a * w + b * c.update(8.0f, w, 12.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.5f, 8.0f, w);
}

void test_pwm_scaling() {
  TEST_ASSERT_EQUAL_INT(4095, voltageToPwm(12.0f, 12.0f));
  TEST_ASSERT_EQUAL_INT(-2047, voltageToPwm(-3.7f, 7.4f));
  TEST_ASSERT_EQUAL_INT(4095, voltageToPwm(12.0f, 7.4f));
  TEST_ASSERT_EQUAL_INT(0, voltageToPwm(5.0f, 0.0f));
}

void test_cell_detection() {
  TEST_ASSERT_EQUAL_INT(0, BatteryMonitor::detectCells(4.9f));
  TEST_ASSERT_EQUAL_INT(2, BatteryMonitor::detectCells(8.4f));
  TEST_ASSERT_EQUAL_INT(2, BatteryMonitor::detectCells(7.0f));
  TEST_ASSERT_EQUAL_INT(3, BatteryMonitor::detectCells(12.6f));
  TEST_ASSERT_EQUAL_INT(3, BatteryMonitor::detectCells(10.5f));
  TEST_ASSERT_EQUAL_INT(4, BatteryMonitor::detectCells(16.8f));
  TEST_ASSERT_EQUAL_INT(4, BatteryMonitor::detectCells(14.0f));
}

void test_cutoff_needs_sustained_low_voltage_and_latches() {
  BatteryMonitor b(3.5f, 3.3f, 2000, 5.0f);
  b.begin(7.8f);
  TEST_ASSERT_EQUAL_INT(2, b.cells());
  uint32_t t = 0;
  for (int i = 0; i < 50; i++) b.update(7.6f, t += 100);
  TEST_ASSERT_TRUE(b.state() == BatteryMonitor::State::OK);
  for (int i = 0; i < 5; i++) b.update(6.0f, t += 100);  // pico corto: aviso, no corte
  TEST_ASSERT_TRUE(b.motorsAllowed());
  for (int i = 0; i < 50; i++) b.update(7.6f, t += 100);
  TEST_ASSERT_TRUE(b.state() == BatteryMonitor::State::OK);
  for (int i = 0; i < 40; i++) b.update(6.4f, t += 100);  // 4 s por debajo de 6,6 V
  TEST_ASSERT_TRUE(b.state() == BatteryMonitor::State::CUTOFF);
  for (int i = 0; i < 40; i++) b.update(8.0f, t += 100);  // se recupera: sigue cortado
  TEST_ASSERT_FALSE(b.motorsAllowed());
}

void test_no_battery_then_plugged() {
  BatteryMonitor b(3.5f, 3.3f, 2000, 5.0f);
  b.begin(0.0f);
  TEST_ASSERT_TRUE(b.state() == BatteryMonitor::State::ABSENT);
  TEST_ASSERT_FALSE(b.motorsAllowed());
  for (int i = 0; i < 30; i++) b.update(12.2f, i * 100);
  TEST_ASSERT_EQUAL_INT(3, b.cells());
  TEST_ASSERT_TRUE(b.motorsAllowed());
}

void test_idle_release_after_delay_and_reactivates() {
  IdleRelease idle(1000, 0.01f);
  const float zero[4] = {0, -0.0f, 0.005f, 0}, one_wheel[4] = {0, 0, 0, -0.5f};
  TEST_ASSERT_FALSE(idle.update(one_wheel, 5000));
  TEST_ASSERT_FALSE(idle.update(zero, 5025));
  TEST_ASSERT_FALSE(idle.update(zero, 6000));
  TEST_ASSERT_TRUE(idle.update(zero, 6025));
  TEST_ASSERT_FALSE(idle.update(one_wheel, 6050));  // reactivación inmediata
  TEST_ASSERT_FALSE(idle.update(zero, 6075));       // y la cuenta empieza de nuevo
  TEST_ASSERT_TRUE(idle.update(zero, 7075));
}

void test_idle_release_survives_millis_overflow() {
  IdleRelease idle(1000, 0.01f);
  const float zero[4] = {0, 0, 0, 0};
  TEST_ASSERT_FALSE(idle.update(zero, 0xFFFFFF00u));
  TEST_ASSERT_FALSE(idle.update(zero, 0x00000010u));
  TEST_ASSERT_TRUE(idle.update(zero, 0x00000400u));
  TEST_ASSERT_TRUE(idle.update(zero, 0xFFFFFF10u));  // una vuelta después sigue suelto
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_forward_inverts_inverse);
  RUN_TEST(test_inverse_signs);
  RUN_TEST(test_limit_keeps_direction);
  RUN_TEST(test_controller_saturates_and_converges_sign);
  RUN_TEST(test_controller_closed_loop_with_first_order_plant);
  RUN_TEST(test_pwm_scaling);
  RUN_TEST(test_cell_detection);
  RUN_TEST(test_cutoff_needs_sustained_low_voltage_and_latches);
  RUN_TEST(test_no_battery_then_plugged);
  RUN_TEST(test_idle_release_after_delay_and_reactivates);
  RUN_TEST(test_idle_release_survives_millis_overflow);
  return UNITY_END();
}
