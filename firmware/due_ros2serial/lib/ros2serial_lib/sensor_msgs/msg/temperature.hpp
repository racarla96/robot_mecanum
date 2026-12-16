#ifndef SENSOR_MSGS__MSG__TEMPERATURE_HPP_
#define SENSOR_MSGS__MSG__TEMPERATURE_HPP_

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

  class Temperature : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      double temperature;
      double variance;

    Temperature():
      header(),
      temperature(0),
      variance(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_double(cdr, this->temperature);

        ucdr_serialize_double(cdr, this->variance);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_double(cdr, &this->temperature);

        ucdr_deserialize_double(cdr, &this->variance);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/Temperature"; };
    const char* getMD5() override { return "RIHS01_72514a14126ab9f8a9abec974c78e5610a367b59db5da355ff1fb982d5bad4b8"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__TEMPERATURE_HPP_
