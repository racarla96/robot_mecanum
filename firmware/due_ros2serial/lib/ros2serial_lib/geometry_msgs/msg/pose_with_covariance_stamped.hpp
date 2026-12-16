#ifndef GEOMETRY_MSGS__MSG__POSEWITHCOVARIANCESTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__POSEWITHCOVARIANCESTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/pose_with_covariance.hpp>

namespace geometry_msgs
{

namespace msg
{

  class PoseWithCovarianceStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::PoseWithCovariance pose;

    PoseWithCovarianceStamped():
      header(),
      pose()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->pose.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->pose.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/PoseWithCovarianceStamped"; };
    const char* getMD5() override { return "RIHS01_26432f9803e43727d3c8f668d1fdb3c630f548af631e2f4e31382371bfea3b6e"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POSEWITHCOVARIANCESTAMPED_HPP_
