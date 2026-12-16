#ifndef GEOMETRY_MSGS__MSG__VECTOR3_HPP_
#define GEOMETRY_MSGS__MSG__VECTOR3_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace geometry_msgs
{

namespace msg
{

  class Vector3 : public ros::Msg
  {
    public:
      double x;
      double y;
      double z;

    Vector3():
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

    const char* getType() override { return "geometry_msgs/msg/Vector3"; };
    const char* getMD5() override { return "RIHS01_cc12fe83e4c02719f1ce8070bfd14aecd40f75a96696a67a2a1f37f7dbb0765d"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__VECTOR3_HPP_
