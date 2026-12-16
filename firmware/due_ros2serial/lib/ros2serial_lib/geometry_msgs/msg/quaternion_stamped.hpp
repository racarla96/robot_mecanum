#ifndef GEOMETRY_MSGS__MSG__QUATERNIONSTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__QUATERNIONSTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/quaternion.hpp>

namespace geometry_msgs
{

namespace msg
{

  class QuaternionStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::Quaternion quaternion;

    QuaternionStamped():
      header(),
      quaternion()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->quaternion.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->quaternion.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/QuaternionStamped"; };
    const char* getMD5() override { return "RIHS01_381add86c6c3160644d228ca342182c7fd6c7fab11c7a85ad817a9cc22dbac6e"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__QUATERNIONSTAMPED_HPP_
