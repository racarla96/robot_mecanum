#ifndef SENSOR_MSGS__MSG__IMU_HPP_
#define SENSOR_MSGS__MSG__IMU_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <geometry_msgs/msg/vector3.hpp>

namespace sensor_msgs
{

namespace msg
{

  class Imu : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::Quaternion orientation;
      double orientation_covariance[9];
      geometry_msgs::msg::Vector3 angular_velocity;
      double angular_velocity_covariance[9];
      geometry_msgs::msg::Vector3 linear_acceleration;
      double linear_acceleration_covariance[9];

    Imu():
      header(),
      orientation(),
      orientation_covariance(),
      angular_velocity(),
      angular_velocity_covariance(),
      linear_acceleration(),
      linear_acceleration_covariance()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->orientation.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->orientation_covariance[i]);

      }
        this->angular_velocity.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->angular_velocity_covariance[i]);

      }
        this->linear_acceleration.cdr_serialize(cdr);

      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->linear_acceleration_covariance[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->orientation.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->orientation_covariance[i]);

      }
        this->angular_velocity.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->angular_velocity_covariance[i]);

      }
        this->linear_acceleration.cdr_deserialize(cdr);

      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->linear_acceleration_covariance[i]);

      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/Imu"; };
    const char* getMD5() override { return "RIHS01_7d9a00ff131080897a5ec7e26e315954b8eae3353c3f995c55faf71574000b5b"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__IMU_HPP_
