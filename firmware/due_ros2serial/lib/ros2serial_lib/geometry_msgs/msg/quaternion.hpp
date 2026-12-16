#ifndef GEOMETRY_MSGS__MSG__QUATERNION_HPP_
#define GEOMETRY_MSGS__MSG__QUATERNION_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace geometry_msgs
{

namespace msg
{

  class Quaternion : public ros::Msg
  {
    public:
      double x;
      double y;
      double z;
      double w;

    Quaternion():
      x(0),
      y(0),
      z(0),
      w(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_double(cdr, this->x);

        ucdr_serialize_double(cdr, this->y);

        ucdr_serialize_double(cdr, this->z);

        ucdr_serialize_double(cdr, this->w);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_double(cdr, &this->x);

        ucdr_deserialize_double(cdr, &this->y);

        ucdr_deserialize_double(cdr, &this->z);

        ucdr_deserialize_double(cdr, &this->w);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Quaternion"; };
    const char* getMD5() override { return "RIHS01_8a765f66778c8ff7c8ab94afcc590a2ed5325a1d9a076ffff38fbce36f458684"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__QUATERNION_HPP_
