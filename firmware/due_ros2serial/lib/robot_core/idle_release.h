#pragma once
#include <stdint.h>
// Reposo: decide cuándo soltar los motores porque la referencia lleva un tiempo a cero.
// Con referencia 0 el lazo puede dejar un PWM pequeño que no mueve la rueda pero hace sonar el motor.

class IdleRelease {
 public:
  // epsilon [rad/s]: por debajo, la referencia cuenta como cero.
  IdleRelease(uint32_t delay_ms, float epsilon) : delay_(delay_ms), eps_(epsilon) {}

  // Llamar en cada ciclo de control. Devuelve true si hay que soltar los motores; con una referencia distinta de
  // cero en cualquier rueda vuelve a false en el mismo ciclo.
  bool update(const float ref[4], uint32_t now_ms) {
    for (int i = 0; i < 4; i++) {
      if (ref[i] > eps_ || ref[i] < -eps_) {
        zero_ = idle_ = false;
        return false;
      }
    }
    if (!zero_) {
      zero_ = true;
      since_ = now_ms;
    }
    // Enclavado: así no se reactiva solo cuando millis() da la vuelta (49 días).
    if (now_ms - since_ >= delay_) idle_ = true;
    return idle_;
  }

 private:
  uint32_t delay_;
  float eps_;
  uint32_t since_ = 0;
  bool zero_ = false;
  bool idle_ = false;
};
