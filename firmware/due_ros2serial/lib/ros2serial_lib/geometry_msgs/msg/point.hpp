#ifndef GEOMETRY_MSGS__MSG__POINT_HPP_
#define GEOMETRY_MSGS__MSG__POINT_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace geometry_msgs
{

namespace msg
{

  class Point : public ros::Msg
  {
    public:
      double x;
      double y;
      double z;

    Point():
      x(0),
      y(0),
      z(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_double(cdr, this->x);

        ucdr_serialize_double(cdr, this->y);

        ucdr_serialize_double(cdr, this->z);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_double(cdr, &this->x);

        ucdr_deserialize_double(cdr, &this->y);

        ucdr_deserialize_double(cdr, &this->z);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Point"; };
    const char* getMD5() override { return "RIHS01_6963084842a9b04494d6b2941d11444708d892da2f4b09843b9c43f42a7f6881"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POINT_HPP_
