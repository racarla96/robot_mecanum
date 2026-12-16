#ifndef GEOMETRY_MSGS__MSG__POSEWITHCOVARIANCE_HPP_
#define GEOMETRY_MSGS__MSG__POSEWITHCOVARIANCE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/pose.hpp>

namespace geometry_msgs
{

namespace msg
{

  class PoseWithCovariance : public ros::Msg
  {
    public:
      geometry_msgs::msg::Pose pose;
      double covariance[36];

    PoseWithCovariance():
      pose(),
      covariance()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->pose.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 36; i++){
        ucdr_serialize_double(cdr, this->covariance[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->pose.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 36; i++){
        ucdr_deserialize_double(cdr, &this->covariance[i]);

      }
        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/PoseWithCovariance"; };
    const char* getMD5() override { return "RIHS01_9a7c0fd234b7f45c6098745ecccd773ca1085670e64107135397aee31c02e1bb"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POSEWITHCOVARIANCE_HPP_
