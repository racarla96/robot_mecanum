#ifndef GEOMETRY_MSGS__MSG__ACCEL_HPP_
#define GEOMETRY_MSGS__MSG__ACCEL_HPP_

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

  class Accel : public ros::Msg
  {
    public:
      geometry_msgs::msg::Vector3 linear;
      geometry_msgs::msg::Vector3 angular;

    Accel():
      linear(),
      angular()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->linear.cdr_serialize(cdr);

        this->angular.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->linear.cdr_deserialize(cdr);

        this->angular.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Accel"; };
    const char* getMD5() override { return "RIHS01_dc448243ded9b1fcbcca24aba0c22f013dae06c354ba2d849571c0a2a3f57ca0"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__ACCEL_HPP_
