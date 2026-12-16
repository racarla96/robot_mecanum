#ifndef GEOMETRY_MSGS__MSG__TWISTWITHCOVARIANCE_HPP_
#define GEOMETRY_MSGS__MSG__TWISTWITHCOVARIANCE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/twist.hpp>

namespace geometry_msgs
{

namespace msg
{

  class TwistWithCovariance : public ros::Msg
  {
    public:
      geometry_msgs::msg::Twist twist;
      double covariance[36];

    TwistWithCovariance():
      twist(),
      covariance()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->twist.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 36; i++){
        ucdr_serialize_double(cdr, this->covariance[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->twist.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 36; i++){
        ucdr_deserialize_double(cdr, &this->covariance[i]);

      }
        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/TwistWithCovariance"; };
    const char* getMD5() override { return "RIHS01_49f574f033f095d8b6cd1beaca5ca7925e296e84af1716d16c89d38b059c8c18"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__TWISTWITHCOVARIANCE_HPP_
