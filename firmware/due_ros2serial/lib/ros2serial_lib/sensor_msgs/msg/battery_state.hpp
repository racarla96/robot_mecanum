#ifndef SENSOR_MSGS__MSG__BATTERYSTATE_HPP_
#define SENSOR_MSGS__MSG__BATTERYSTATE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>

namespace sensor_msgs
{

namespace msg
{

  class BatteryState : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      float voltage;
      float temperature;
      float current;
      float charge;
      float capacity;
      float design_capacity;
      float percentage;
      uint8_t power_supply_status;
      uint8_t power_supply_health;
      uint8_t power_supply_technology;
      bool present;
      uint32_t cell_voltage_length;
      typedef float _cell_voltage_type;
      _cell_voltage_type st_cell_voltage;
      _cell_voltage_type * cell_voltage;
      uint32_t cell_temperature_length;
      typedef float _cell_temperature_type;
      _cell_temperature_type st_cell_temperature;
      _cell_temperature_type * cell_temperature;
      const char* location;
      const char* serial_number;
      enum { POWER_SUPPLY_STATUS_UNKNOWN = 0 };
      enum { POWER_SUPPLY_STATUS_CHARGING = 1 };
      enum { POWER_SUPPLY_STATUS_DISCHARGING = 2 };
      enum { POWER_SUPPLY_STATUS_NOT_CHARGING = 3 };
      enum { POWER_SUPPLY_STATUS_FULL = 4 };
      enum { POWER_SUPPLY_HEALTH_UNKNOWN = 0 };
      enum { POWER_SUPPLY_HEALTH_GOOD = 1 };
      enum { POWER_SUPPLY_HEALTH_OVERHEAT = 2 };
      enum { POWER_SUPPLY_HEALTH_DEAD = 3 };
      enum { POWER_SUPPLY_HEALTH_OVERVOLTAGE = 4 };
      enum { POWER_SUPPLY_HEALTH_UNSPEC_FAILURE = 5 };
      enum { POWER_SUPPLY_HEALTH_COLD = 6 };
      enum { POWER_SUPPLY_HEALTH_WATCHDOG_TIMER_EXPIRE = 7 };
      enum { POWER_SUPPLY_HEALTH_SAFETY_TIMER_EXPIRE = 8 };
      enum { POWER_SUPPLY_TECHNOLOGY_UNKNOWN = 0 };
      enum { POWER_SUPPLY_TECHNOLOGY_NIMH = 1 };
      enum { POWER_SUPPLY_TECHNOLOGY_LION = 2 };
      enum { POWER_SUPPLY_TECHNOLOGY_LIPO = 3 };
      enum { POWER_SUPPLY_TECHNOLOGY_LIFE = 4 };
      enum { POWER_SUPPLY_TECHNOLOGY_NICD = 5 };
      enum { POWER_SUPPLY_TECHNOLOGY_LIMN = 6 };
      enum { POWER_SUPPLY_TECHNOLOGY_TERNARY = 7 };
      enum { POWER_SUPPLY_TECHNOLOGY_VRLA = 8 };

    BatteryState():
      header(),
      voltage(0),
      temperature(0),
      current(0),
      charge(0),
      capacity(0),
      design_capacity(0),
      percentage(0),
      power_supply_status(0),
      power_supply_health(0),
      power_supply_technology(0),
      present(0),
      cell_voltage_length(0), st_cell_voltage(), cell_voltage(nullptr),
      cell_temperature_length(0), st_cell_temperature(), cell_temperature(nullptr),
      location(""),
      serial_number("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_float(cdr, this->voltage);

        ucdr_serialize_float(cdr, this->temperature);

        ucdr_serialize_float(cdr, this->current);

        ucdr_serialize_float(cdr, this->charge);

        ucdr_serialize_float(cdr, this->capacity);

        ucdr_serialize_float(cdr, this->design_capacity);

        ucdr_serialize_float(cdr, this->percentage);

        ucdr_serialize_uint8_t(cdr, this->power_supply_status);

        ucdr_serialize_uint8_t(cdr, this->power_supply_health);

        ucdr_serialize_uint8_t(cdr, this->power_supply_technology);

        ucdr_serialize_bool(cdr, this->present);

      ucdr_serialize_uint32_t(cdr, this->cell_voltage_length);
      for (uint32_t i = 0; i < cell_voltage_length; i++){
        ucdr_serialize_float(cdr, this->cell_voltage[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->cell_temperature_length);
      for (uint32_t i = 0; i < cell_temperature_length; i++){
        ucdr_serialize_float(cdr, this->cell_temperature[i]);

      }
        ucdr_serialize_string(cdr, this->location);

        ucdr_serialize_string(cdr, this->serial_number);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_float(cdr, &this->voltage);

        ucdr_deserialize_float(cdr, &this->temperature);

        ucdr_deserialize_float(cdr, &this->current);

        ucdr_deserialize_float(cdr, &this->charge);

        ucdr_deserialize_float(cdr, &this->capacity);

        ucdr_deserialize_float(cdr, &this->design_capacity);

        ucdr_deserialize_float(cdr, &this->percentage);

        ucdr_deserialize_uint8_t(cdr, &this->power_supply_status);

        ucdr_deserialize_uint8_t(cdr, &this->power_supply_health);

        ucdr_deserialize_uint8_t(cdr, &this->power_supply_technology);

        ucdr_deserialize_bool(cdr, &this->present);

      uint32_t cell_voltage_lengthT;
      ucdr_deserialize_uint32_t(cdr, &cell_voltage_lengthT);
      if(cell_voltage_lengthT > this->cell_voltage_length)
        this->cell_voltage = (float*)realloc(this->cell_voltage, cell_voltage_lengthT * sizeof(float));
      cell_voltage_length = cell_voltage_lengthT;
      for( uint32_t i = 0; i < cell_voltage_length; i++){
        ucdr_deserialize_float(cdr, &this->st_cell_voltage);

        memcpy( &(this->cell_voltage[i]), &(this->st_cell_voltage), sizeof(float));
      }
      uint32_t cell_temperature_lengthT;
      ucdr_deserialize_uint32_t(cdr, &cell_temperature_lengthT);
      if(cell_temperature_lengthT > this->cell_temperature_length)
        this->cell_temperature = (float*)realloc(this->cell_temperature, cell_temperature_lengthT * sizeof(float));
      cell_temperature_length = cell_temperature_lengthT;
      for( uint32_t i = 0; i < cell_temperature_length; i++){
        ucdr_deserialize_float(cdr, &this->st_cell_temperature);

        memcpy( &(this->cell_temperature[i]), &(this->st_cell_temperature), sizeof(float));
      }
        uint32_t location_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &location_str_len))
        {
            return false; // Failed to read string length
        }

        this->location = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->location[location_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, location_str_len);

        uint32_t serial_number_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &serial_number_str_len))
        {
            return false; // Failed to read string length
        }

        this->serial_number = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->serial_number[serial_number_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, serial_number_str_len);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/BatteryState"; };
    const char* getMD5() override { return "RIHS01_4bee5dfce981c98faa6828b868307a0a73f992ed0789f374ee96c8f840e69741"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__BATTERYSTATE_HPP_
