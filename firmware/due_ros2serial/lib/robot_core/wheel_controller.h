#pragma once
// Controlador de velocidad de rueda identificado (T = 25 ms). Salida en voltios.
// Es el mismo controlador del firmware micro-ROS de 2025:
//   u[k] = Ed(z) e[k] + Ad(z) u[k-1]
//   Ed(z) = (0.1 - 0.06586 z^-1) / (1 - 0.9512 z^-1)
//   Ad(z) = 0.04877 / (1 - 0.9512 z^-1)

class FirstOrderSection {
 public:
  FirstOrderSection(float a, float b0, float b1 = 0.0f) : a_(a), b0_(b0), b1_(b1) {}
  float update(float u) {
    float y = a_ * y_prev_ + b0_ * u + b1_ * u_prev_;
    y_prev_ = y;
    u_prev_ = u;
    return y;
  }
  void reset() { y_prev_ = 0.0f; u_prev_ = 0.0f; }

 private:
  float a_, b0_, b1_;
  float y_prev_ = 0.0f;
  float u_prev_ = 0.0f;
};

class WheelSpeedController {
 public:
  explicit WheelSpeedController(float u_max) : u_max_(u_max) {}

  // ref y meas en rad/s; devuelve la tensión a aplicar [V], saturada a +-u_limit.
  float update(float ref, float meas, float u_limit) {
    if (u_limit > u_max_) u_limit = u_max_;
    float u = error_block_.update(ref - meas) + output_block_.update(u_prev_);
    if (u > u_limit) u = u_limit;
    if (u < -u_limit) u = -u_limit;
    u_prev_ = u;
    return u;
  }

  void reset() {
    error_block_.reset();
    output_block_.reset();
    u_prev_ = 0.0f;
  }

 private:
  FirstOrderSection error_block_{0.9512f, 0.1f, -0.06586f};
  FirstOrderSection output_block_{0.9512f, 0.04877f};
  float u_max_;
  float u_prev_ = 0.0f;
};

// Convierte una tensión deseada en un comando PWM de 12 bits con signo según la tensión de alimentación.
inline int voltageToPwm(float u, float supply_v) {
  if (supply_v < 1.0f) return 0;
  float d = u / supply_v * 4095.0f;
  if (d > 4095.0f) d = 4095.0f;
  if (d < -4095.0f) d = -4095.0f;
  return static_cast<int>(d);
}
