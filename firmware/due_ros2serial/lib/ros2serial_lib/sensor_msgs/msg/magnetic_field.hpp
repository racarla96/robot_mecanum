#ifndef SENSOR_MSGS__MSG__MAGNETICFIELD_HPP_
#define SENSOR_MSGS__MSG__MAGNETICFIELD_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/vector3.hpp>

namespace sensor_msgs
{

namespace msg
{

  class MagneticField : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::Vector3 magnetic_field;
      double magnetic_field_covariance[9];

    MagneticField():
      header(),
      magnetic_field(),
      magnetic_field_covariance()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->magnetic_field.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->magnetic_field_covariance[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->magnetic_field.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->magnetic_field_covariance[i]);

      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/MagneticField"; };
    const char* getMD5() override { return "RIHS01_e80f32f56a20486c9923008fc1a1db07bbb273cbbf6a5b3bfa00835ee00e4dff"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__MAGNETICFIELD_HPP_
