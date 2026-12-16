#ifndef GEOMETRY_MSGS__MSG__TWISTWITHCOVARIANCESTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__TWISTWITHCOVARIANCESTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/twist_with_covariance.hpp>

namespace geometry_msgs
{

namespace msg
{

  class TwistWithCovarianceStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::TwistWithCovariance twist;

    TwistWithCovarianceStamped():
      header(),
      twist()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->twist.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->twist.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/TwistWithCovarianceStamped"; };
    const char* getMD5() override { return "RIHS01_77b67434531e6529b7a0091357b186b6ebdb17fd9ffd3e0c7ce9d3fb11a44563"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__TWISTWITHCOVARIANCESTAMPED_HPP_
