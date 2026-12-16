#ifndef GEOMETRY_MSGS__MSG__ACCELWITHCOVARIANCE_HPP_
#define GEOMETRY_MSGS__MSG__ACCELWITHCOVARIANCE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/accel.hpp>

namespace geometry_msgs
{

namespace msg
{

  class AccelWithCovariance : public ros::Msg
  {
    public:
      geometry_msgs::msg::Accel accel;
      double covariance[36];

    AccelWithCovariance():
      accel(),
      covariance()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->accel.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 36; i++){
        ucdr_serialize_double(cdr, this->covariance[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->accel.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 36; i++){
        ucdr_deserialize_double(cdr, &this->covariance[i]);

      }
        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/AccelWithCovariance"; };
    const char* getMD5() override { return "RIHS01_230d51bd53bc36f260574e73b42941cefe44684753480b6fc330c032c5db5997"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__ACCELWITHCOVARIANCE_HPP_
