#ifndef GEOMETRY_MSGS__MSG__POSE_HPP_
#define GEOMETRY_MSGS__MSG__POSE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/point.hpp>
#include <geometry_msgs/msg/quaternion.hpp>

namespace geometry_msgs
{

namespace msg
{

  class Pose : public ros::Msg
  {
    public:
      geometry_msgs::msg::Point position;
      geometry_msgs::msg::Quaternion orientation;

    Pose():
      position(),
      orientation()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->position.cdr_serialize(cdr);

        this->orientation.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->position.cdr_deserialize(cdr);

        this->orientation.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Pose"; };
    const char* getMD5() override { return "RIHS01_d501954e9476cea2996984e812054b68026ae0bfae789d9a10b23daf35cc90fa"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POSE_HPP_
