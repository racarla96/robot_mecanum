#ifndef SENSOR_MSGS__MSG__REGIONOFINTEREST_HPP_
#define SENSOR_MSGS__MSG__REGIONOFINTEREST_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace sensor_msgs
{

namespace msg
{

  class RegionOfInterest : public ros::Msg
  {
    public:
      uint32_t x_offset;
      uint32_t y_offset;
      uint32_t height;
      uint32_t width;
      bool do_rectify;

    RegionOfInterest():
      x_offset(0),
      y_offset(0),
      height(0),
      width(0),
      do_rectify(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint32_t(cdr, this->x_offset);

        ucdr_serialize_uint32_t(cdr, this->y_offset);

        ucdr_serialize_uint32_t(cdr, this->height);

        ucdr_serialize_uint32_t(cdr, this->width);

        ucdr_serialize_bool(cdr, this->do_rectify);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint32_t(cdr, &this->x_offset);

        ucdr_deserialize_uint32_t(cdr, &this->y_offset);

        ucdr_deserialize_uint32_t(cdr, &this->height);

        ucdr_deserialize_uint32_t(cdr, &this->width);

        ucdr_deserialize_bool(cdr, &this->do_rectify);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/RegionOfInterest"; };
    const char* getMD5() override { return "RIHS01_ad16bcba5f9131dcdba6fbded19f726f5440e3c513b4fb586dd3027eeed8abb1"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__REGIONOFINTEREST_HPP_
