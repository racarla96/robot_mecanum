#ifndef GEOMETRY_MSGS__MSG__POINT32_HPP_
#define GEOMETRY_MSGS__MSG__POINT32_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace geometry_msgs
{

namespace msg
{

  class Point32 : public ros::Msg
  {
    public:
      float x;
      float y;
      float z;

    Point32():
      x(0),
      y(0),
      z(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_float(cdr, this->x);

        ucdr_serialize_float(cdr, this->y);

        ucdr_serialize_float(cdr, this->z);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_float(cdr, &this->x);

        ucdr_deserialize_float(cdr, &this->y);

        ucdr_deserialize_float(cdr, &this->z);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Point32"; };
    const char* getMD5() override { return "RIHS01_2fc4db7cae16a4582c79a56b66173a8d48d52c7dc520ddc55a0d4bcf2a4bfdbc"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POINT32_HPP_
