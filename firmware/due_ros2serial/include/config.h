#pragma once
// Parámetros del robot. Cambiar aquí, no en el código.

// --- Geometría (medir en el robot: ver docs/modelo_y_estimacion.md, nota sobre L) ---
constexpr float WHEEL_RADIUS = 0.05f;  // [m]
constexpr float HALF_LENGTH_X = 0.15f; // Lx [m]
constexpr float HALF_WIDTH_Y = 0.15f;  // Ly [m]

// --- Motores y encoders ---
constexpr float ENCODER_CPR = 64.0f;   // cuentas por vuelta del motor (cuadratura)
constexpr float GEAR_RATIO = 70.0f;
constexpr float MOTOR_NOMINAL_V = 10.5f;  // tensión máxima aplicada a los motores [V] (salida del regulador LTC)
// Signo de cada encoder y de cada motor (FL, FR, RL, RR) para que + sea avance.
constexpr int ENCODER_SIGN[4] = {-1, -1, -1, -1};
constexpr int MOTOR_SIGN[4] = {-1, 1, 1, 1};
// Pines de los encoders (A, B) en el Due.
constexpr int ENCODER_PINS[4][2] = {{5, 4}, {3, 2}, {9, 8}, {7, 6}};
// Canal del Motor Shield V2 para FL, FR, RL, RR.
constexpr int MOTOR_CHANNEL[4] = {1, 2, 3, 4};

// --- Control ---
constexpr unsigned long CONTROL_PERIOD_US = 25000;  // 40 Hz
constexpr unsigned long COMMAND_TIMEOUT_MS = 500;   // watchdog de consignas
constexpr unsigned long IDLE_RELEASE_MS = 1000;     // referencia a cero durante este tiempo: soltar los motores
constexpr float IDLE_REF_EPSILON = 0.01f;           // [rad/s] por debajo, la referencia cuenta como cero
constexpr float MAX_WHEEL_SPEED = 16.0f;             // [rad/s], ~150 rpm de salida

// --- Alimentación ---
// 0: motores alimentados directamente de la batería (el PWM se escala con la tensión medida).
// 1: motores alimentados por un buck-boost regulado a MOTOR_NOMINAL_V.
#define MOTOR_SUPPLY_REGULATED 1
// Pin que habilita el convertidor (HIGH = encendido). -1 si no está cableado.
constexpr int POWER_ENABLE_PIN = -1;
constexpr float CELL_WARN_V = 3.5f;     // aviso por celda
constexpr float CELL_CUTOFF_V = 3.3f;   // corte por celda
constexpr unsigned long CUTOFF_DELAY_MS = 2000;  // tiempo por debajo del corte antes de cortar
constexpr float BATTERY_ABSENT_V = 5.0f;  // por debajo: solo USB, sin batería
// Vatímetro INA226 en el bus Wire (pines 20 SDA, 21 SCL), shunt R010.
constexpr uint8_t INA226_ADDRESS = 0x40;
constexpr float INA226_SHUNT_OHM = 0.010f;

// --- Comunicación ---
constexpr long SERIAL_BAUD = 115200;
constexpr int LED_PIN = 13;
