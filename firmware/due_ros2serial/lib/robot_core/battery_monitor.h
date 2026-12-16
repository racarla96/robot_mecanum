#pragma once
#include <stdint.h>
// Supervisión de batería LiPo: detección de celdas, aviso y corte por descarga.

class BatteryMonitor {
 public:
  enum class State : uint8_t { ABSENT, OK, WARNING, CUTOFF };

  BatteryMonitor(float warn_cell_v, float cutoff_cell_v, uint32_t cutoff_delay_ms, float absent_v)
      : warn_(warn_cell_v), cutoff_(cutoff_cell_v), delay_(cutoff_delay_ms), absent_v_(absent_v) {}

  // Detecta el número de celdas con la tensión en reposo (máx. 4,35 V por celda).
  static int detectCells(float v) {
    if (v < 5.0f) return 0;
    if (v <= 8.7f) return 2;
    if (v <= 13.05f) return 3;
    if (v <= 17.4f) return 4;
    if (v <= 21.75f) return 5;
    return 6;
  }

  void begin(float resting_voltage) {
    cells_ = detectCells(resting_voltage);
    filtered_ = resting_voltage;
    state_ = cells_ == 0 ? State::ABSENT : State::OK;
  }

  // Llamar periódicamente con la tensión medida. El corte queda enclavado hasta reiniciar.
  State update(float v, uint32_t now_ms) {
    filtered_ += 0.2f * (v - filtered_);
    if (state_ == State::CUTOFF) return state_;
    if (cells_ == 0) {
      // Batería conectada después de arrancar: esperar 0,5 s de lectura estable.
      if (v > absent_v_) {
        if (!present_) { present_ = true; present_since_ = now_ms; }
        if (now_ms - present_since_ >= 500) begin(v);
      } else {
        present_ = false;
      }
      return state_;
    }
    const float cell = filtered_ / cells_;
    if (cell < cutoff_) {
      if (!below_) { below_ = true; below_since_ = now_ms; }
      if (now_ms - below_since_ >= delay_) state_ = State::CUTOFF;
      else state_ = State::WARNING;
    } else {
      below_ = false;
      state_ = cell < warn_ ? State::WARNING : State::OK;
    }
    return state_;
  }

  int cells() const { return cells_; }
  float voltage() const { return filtered_; }
  float cellVoltage() const { return cells_ ? filtered_ / cells_ : 0.0f; }
  State state() const { return state_; }
  bool motorsAllowed() const { return state_ == State::OK || state_ == State::WARNING; }

  // Porcentaje aproximado (lineal entre corte y 4,2 V por celda). Solo orientativo.
  float percentage() const {
    if (!cells_) return 0.0f;
    float p = (cellVoltage() - cutoff_) / (4.2f - cutoff_);
    return p < 0 ? 0 : (p > 1 ? 1 : p);
  }

 private:
  float warn_, cutoff_;
  uint32_t delay_;
  float absent_v_;
  int cells_ = 0;
  float filtered_ = 0.0f;
  bool below_ = false;
  bool present_ = false;
  uint32_t present_since_ = 0;
  uint32_t below_since_ = 0;
  State state_ = State::ABSENT;
};
