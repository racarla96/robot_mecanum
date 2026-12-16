#ifndef GEOMETRY_MSGS__MSG__TWIST_HPP_
#define GEOMETRY_MSGS__MSG__TWIST_HPP_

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

  class Twist : public ros::Msg
  {
    public:
      geometry_msgs::msg::Vector3 linear;
      geometry_msgs::msg::Vector3 angular;

    Twist():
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

    const char* getType() override { return "geometry_msgs/msg/Twist"; };
    const char* getMD5() override { return "RIHS01_9c45bf16fe0983d80e3cfe750d6835843d265a9a6c46bd2e609fcddde6fb8d2a"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__TWIST_HPP_
