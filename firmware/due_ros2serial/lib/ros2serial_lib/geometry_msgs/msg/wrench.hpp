#ifndef GEOMETRY_MSGS__MSG__WRENCH_HPP_
#define GEOMETRY_MSGS__MSG__WRENCH_HPP_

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

  class Wrench : public ros::Msg
  {
    public:
      geometry_msgs::msg::Vector3 force;
      geometry_msgs::msg::Vector3 torque;

    Wrench():
      force(),
      torque()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->force.cdr_serialize(cdr);

        this->torque.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->force.cdr_deserialize(cdr);

        this->torque.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Wrench"; };
    const char* getMD5() override { return "RIHS01_018e8519d57c16adbe97c9fe1460ef21fec7e31bc541de3d653a35895677ce52"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__WRENCH_HPP_
