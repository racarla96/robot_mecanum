#ifndef GEOMETRY_MSGS__MSG__VECTOR3STAMPED_HPP_
#define GEOMETRY_MSGS__MSG__VECTOR3STAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/vector3.hpp>

namespace geometry_msgs
{

namespace msg
{

  class Vector3Stamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::Vector3 vector;

    Vector3Stamped():
      header(),
      vector()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->vector.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->vector.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Vector3Stamped"; };
    const char* getMD5() override { return "RIHS01_d4829622288cbb443886e7ea94ea5671a3b1be6bab4ad04224432a65f7d7887a"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__VECTOR3STAMPED_HPP_
