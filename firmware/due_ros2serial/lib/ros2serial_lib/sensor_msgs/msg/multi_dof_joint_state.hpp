#ifndef SENSOR_MSGS__MSG__MULTIDOFJOINTSTATE_HPP_
#define SENSOR_MSGS__MSG__MULTIDOFJOINTSTATE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/transform.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <geometry_msgs/msg/wrench.hpp>

namespace sensor_msgs
{

namespace msg
{

  class MultiDOFJointState : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t joint_names_length;
      typedef char* _joint_names_type;
      _joint_names_type st_joint_names;
      _joint_names_type * joint_names;
      uint32_t transforms_length;
      typedef geometry_msgs::msg::Transform _transforms_type;
      _transforms_type st_transforms;
      _transforms_type * transforms;
      uint32_t twist_length;
      typedef geometry_msgs::msg::Twist _twist_type;
      _twist_type st_twist;
      _twist_type * twist;
      uint32_t wrench_length;
      typedef geometry_msgs::msg::Wrench _wrench_type;
      _wrench_type st_wrench;
      _wrench_type * wrench;

    MultiDOFJointState():
      header(),
      joint_names_length(0), st_joint_names(), joint_names(nullptr),
      transforms_length(0), st_transforms(), transforms(nullptr),
      twist_length(0), st_twist(), twist(nullptr),
      wrench_length(0), st_wrench(), wrench(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->joint_names_length);
      for (uint32_t i = 0; i < joint_names_length; i++){
        ucdr_serialize_string(cdr, this->joint_names[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->transforms_length);
      for (uint32_t i = 0; i < transforms_length; i++){
        this->transforms[i].cdr_serialize(cdr);

      }
      ucdr_serialize_uint32_t(cdr, this->twist_length);
      for (uint32_t i = 0; i < twist_length; i++){
        this->twist[i].cdr_serialize(cdr);

      }
      ucdr_serialize_uint32_t(cdr, this->wrench_length);
      for (uint32_t i = 0; i < wrench_length; i++){
        this->wrench[i].cdr_serialize(cdr);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

      uint32_t joint_names_lengthT;
      ucdr_deserialize_uint32_t(cdr, &joint_names_lengthT);
      if(joint_names_lengthT > this->joint_names_length)
        this->joint_names = (char**)realloc(this->joint_names, joint_names_lengthT * sizeof(char*));
      joint_names_length = joint_names_lengthT;
      for( uint32_t i = 0; i < joint_names_length; i++){
        uint32_t st_joint_names_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &st_joint_names_str_len))
        {
            return false; // Failed to read string length
        }

        this->st_joint_names = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->st_joint_names[st_joint_names_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, st_joint_names_str_len);

        memcpy( &(this->joint_names[i]), &(this->st_joint_names), sizeof(char*));
      }
      uint32_t transforms_lengthT;
      ucdr_deserialize_uint32_t(cdr, &transforms_lengthT);
      if(transforms_lengthT > this->transforms_length)
        this->transforms = (geometry_msgs::msg::Transform*)realloc(this->transforms, transforms_lengthT * sizeof(geometry_msgs::msg::Transform));
      transforms_length = transforms_lengthT;
      for( uint32_t i = 0; i < transforms_length; i++){
        this->st_transforms.cdr_deserialize(cdr);

        memcpy( &(this->transforms[i]), &(this->st_transforms), sizeof(geometry_msgs::msg::Transform));
      }
      uint32_t twist_lengthT;
      ucdr_deserialize_uint32_t(cdr, &twist_lengthT);
      if(twist_lengthT > this->twist_length)
        this->twist = (geometry_msgs::msg::Twist*)realloc(this->twist, twist_lengthT * sizeof(geometry_msgs::msg::Twist));
      twist_length = twist_lengthT;
      for( uint32_t i = 0; i < twist_length; i++){
        this->st_twist.cdr_deserialize(cdr);

        memcpy( &(this->twist[i]), &(this->st_twist), sizeof(geometry_msgs::msg::Twist));
      }
      uint32_t wrench_lengthT;
      ucdr_deserialize_uint32_t(cdr, &wrench_lengthT);
      if(wrench_lengthT > this->wrench_length)
        this->wrench = (geometry_msgs::msg::Wrench*)realloc(this->wrench, wrench_lengthT * sizeof(geometry_msgs::msg::Wrench));
      wrench_length = wrench_lengthT;
      for( uint32_t i = 0; i < wrench_length; i++){
        this->st_wrench.cdr_deserialize(cdr);

        memcpy( &(this->wrench[i]), &(this->st_wrench), sizeof(geometry_msgs::msg::Wrench));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/MultiDOFJointState"; };
    const char* getMD5() override { return "RIHS01_4d4ded702cfba7ff3ec783835c1a1425f75e53939a430ff355d1fee4b3bbc40b"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__MULTIDOFJOINTSTATE_HPP_
