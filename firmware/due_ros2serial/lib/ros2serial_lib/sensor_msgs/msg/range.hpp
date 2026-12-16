#ifndef SENSOR_MSGS__MSG__RANGE_HPP_
#define SENSOR_MSGS__MSG__RANGE_HPP_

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

  class Range : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint8_t radiation_type;
      float field_of_view;
      float min_range;
      float max_range;
      float range;
      float variance;
      enum { ULTRASOUND = 0 };
      enum { INFRARED = 1 };

    Range():
      header(),
      radiation_type(0),
      field_of_view(0),
      min_range(0),
      max_range(0),
      range(0),
      variance(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_uint8_t(cdr, this->radiation_type);

        ucdr_serialize_float(cdr, this->field_of_view);

        ucdr_serialize_float(cdr, this->min_range);

        ucdr_serialize_float(cdr, this->max_range);

        ucdr_serialize_float(cdr, this->range);

        ucdr_serialize_float(cdr, this->variance);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_uint8_t(cdr, &this->radiation_type);

        ucdr_deserialize_float(cdr, &this->field_of_view);

        ucdr_deserialize_float(cdr, &this->min_range);

        ucdr_deserialize_float(cdr, &this->max_range);

        ucdr_deserialize_float(cdr, &this->range);

        ucdr_deserialize_float(cdr, &this->variance);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/Range"; };
    const char* getMD5() override { return "RIHS01_b42b62562e93cbfe9d42b82fe5994dfa3d63d7d5c90a317981703f7388adff3a"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__RANGE_HPP_
