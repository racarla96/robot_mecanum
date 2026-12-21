#pragma once
// Driver mínimo del INA226 (tensión de bus y corriente por el shunt).
// Registros: 0x00 configuración, 0x01 shunt (2,5 uV/LSB), 0x02 bus (1,25 mV/LSB), 0xFF die ID (0x2260).
#include <Arduino.h>
#include <Wire.h>

class Ina226 {
 public:
  Ina226(TwoWire* wire, uint8_t address, float shunt_ohm) : wire_(wire), addr_(address), shunt_ohm_(shunt_ohm) {}

  // Comprueba que es un INA226 y lo configura: promedio de 16 muestras, 1,1 ms por conversión,
  // shunt y bus en continuo (~35 ms por lectura completa).
  bool begin() {
    uint16_t die;
    if (!read(0xFF, die) || die != 0x2260) return false;
    return write(0x00, 0x4527);
  }

  float busVoltage() {  // [V]
    uint16_t v;
    return read(0x02, v) ? v * 0.00125f : 0.0f;
  }

  float current() {  // [A], positivo con la corriente de la entrada a la salida (descarga)
    uint16_t v;
    return read(0x01, v) ? static_cast<int16_t>(v) * 2.5e-6f / shunt_ohm_ : 0.0f;
  }

 private:
  bool read(uint8_t reg, uint16_t& v) {
    wire_->beginTransmission(addr_);
    wire_->write(reg);
    if (wire_->endTransmission() != 0) return false;
    if (wire_->requestFrom(static_cast<int>(addr_), 2) != 2) return false;
    v = static_cast<uint16_t>(wire_->read() << 8);
    v |= static_cast<uint16_t>(wire_->read());
    return true;
  }

  bool write(uint8_t reg, uint16_t v) {
    wire_->beginTransmission(addr_);
    wire_->write(reg);
    wire_->write(static_cast<uint8_t>(v >> 8));
    wire_->write(static_cast<uint8_t>(v & 0xFF));
    return wire_->endTransmission() == 0;
  }

  TwoWire* wire_;
  uint8_t addr_;
  float shunt_ohm_;
};
