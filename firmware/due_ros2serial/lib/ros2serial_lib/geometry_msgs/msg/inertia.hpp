#ifndef GEOMETRY_MSGS__MSG__INERTIA_HPP_
#define GEOMETRY_MSGS__MSG__INERTIA_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/vector3.hpp>

namespace geometry_msgs
{

namespace msg
{

  class Inertia : public ros::Msg
  {
    public:
      double m;
      geometry_msgs::msg::Vector3 com;
      double ixx;
      double ixy;
      double ixz;
      double iyy;
      double iyz;
      double izz;

    Inertia():
      m(0),
      com(),
      ixx(0),
      ixy(0),
      ixz(0),
      iyy(0),
      iyz(0),
      izz(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_double(cdr, this->m);

        this->com.cdr_serialize(cdr);

        ucdr_serialize_double(cdr, this->ixx);

        ucdr_serialize_double(cdr, this->ixy);

        ucdr_serialize_double(cdr, this->ixz);

        ucdr_serialize_double(cdr, this->iyy);

        ucdr_serialize_double(cdr, this->iyz);

        ucdr_serialize_double(cdr, this->izz);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_double(cdr, &this->m);

        this->com.cdr_deserialize(cdr);

        ucdr_deserialize_double(cdr, &this->ixx);

        ucdr_deserialize_double(cdr, &this->ixy);

        ucdr_deserialize_double(cdr, &this->ixz);

        ucdr_deserialize_double(cdr, &this->iyy);

        ucdr_deserialize_double(cdr, &this->iyz);

        ucdr_deserialize_double(cdr, &this->izz);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Inertia"; };
    const char* getMD5() override { return "RIHS01_2ddd5dab5c347825ba2e56c895ddccfd0b8efe53ae931bf67f905529930b4bd7"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__INERTIA_HPP_
