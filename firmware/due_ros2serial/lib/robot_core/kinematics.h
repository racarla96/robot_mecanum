#pragma once
// Cinemática mecanum. Orden de ruedas: FL, FR, RL, RR. Misma convención que mecanum_drive_controller.

struct Twist2D {
  float vx;  // [m/s]
  float vy;  // [m/s]
  float wz;  // [rad/s]
};

class MecanumKinematics {
 public:
  MecanumKinematics(float wheel_radius, float lx, float ly)
      : r_(wheel_radius), l_(lx + ly) {}

  // Velocidad del robot -> velocidad angular de cada rueda [rad/s].
  void inverse(const Twist2D& v, float w[4]) const {
    w[0] = (v.vx - v.vy - l_ * v.wz) / r_;
    w[1] = (v.vx + v.vy + l_ * v.wz) / r_;
    w[2] = (v.vx + v.vy - l_ * v.wz) / r_;
    w[3] = (v.vx - v.vy + l_ * v.wz) / r_;
  }

  // Velocidad de las ruedas -> velocidad del robot (mínimos cuadrados).
  Twist2D forward(const float w[4]) const {
    Twist2D v;
    v.vx = (w[0] + w[1] + w[2] + w[3]) * r_ / 4.0f;
    v.vy = (-w[0] + w[1] + w[2] - w[3]) * r_ / 4.0f;
    v.wz = (-w[0] + w[1] - w[2] + w[3]) * r_ / (4.0f * l_);
    return v;
  }

  // Residuo de deslizamiento: 0 si las 4 ruedas son coherentes con un movimiento rígido.
  static float slipResidual(const float w[4]) { return w[0] + w[1] - w[2] - w[3]; }

  // Escala las 4 consignas para que ninguna supere max_speed conservando la dirección del movimiento.
  static void limit(float w[4], float max_speed) {
    float m = 0.0f;
    for (int i = 0; i < 4; i++) {
      float a = w[i] < 0 ? -w[i] : w[i];
      if (a > m) m = a;
    }
    if (m > max_speed) {
      float k = max_speed / m;
      for (int i = 0; i < 4; i++) w[i] *= k;
    }
  }

 private:
  float r_;
  float l_;
};
