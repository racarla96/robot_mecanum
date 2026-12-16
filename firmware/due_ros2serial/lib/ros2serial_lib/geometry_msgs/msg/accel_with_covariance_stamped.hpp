#ifndef GEOMETRY_MSGS__MSG__ACCELWITHCOVARIANCESTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__ACCELWITHCOVARIANCESTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/accel_with_covariance.hpp>

namespace geometry_msgs
{

namespace msg
{

  class AccelWithCovarianceStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::AccelWithCovariance accel;

    AccelWithCovarianceStamped():
      header(),
      accel()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->accel.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->accel.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/AccelWithCovarianceStamped"; };
    const char* getMD5() override { return "RIHS01_61c9ad8928e71dd95ce791b2f02809ee2a0bbcc42cd0e4047fd00a822a08e444"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__ACCELWITHCOVARIANCESTAMPED_HPP_
