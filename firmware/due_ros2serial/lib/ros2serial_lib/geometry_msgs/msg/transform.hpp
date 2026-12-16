#ifndef GEOMETRY_MSGS__MSG__TRANSFORM_HPP_
#define GEOMETRY_MSGS__MSG__TRANSFORM_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/vector3.hpp>
#include <geometry_msgs/msg/quaternion.hpp>

namespace geometry_msgs
{

namespace msg
{

  class Transform : public ros::Msg
  {
    public:
      geometry_msgs::msg::Vector3 translation;
      geometry_msgs::msg::Quaternion rotation;

    Transform():
      translation(),
      rotation()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->translation.cdr_serialize(cdr);

        this->rotation.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->translation.cdr_deserialize(cdr);

        this->rotation.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Transform"; };
    const char* getMD5() override { return "RIHS01_beb83fbe698636351461f6f35d1abb20010c43d55374d81bd041f1ba2581fddc"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__TRANSFORM_HPP_
