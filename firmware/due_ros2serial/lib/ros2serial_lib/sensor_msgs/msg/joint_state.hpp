#ifndef SENSOR_MSGS__MSG__JOINTSTATE_HPP_
#define SENSOR_MSGS__MSG__JOINTSTATE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>

namespace sensor_msgs
{

namespace msg
{

  class JointState : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t name_length;
      typedef char* _name_type;
      _name_type st_name;
      _name_type * name;
      uint32_t position_length;
      typedef double _position_type;
      _position_type st_position;
      _position_type * position;
      uint32_t velocity_length;
      typedef double _velocity_type;
      _velocity_type st_velocity;
      _velocity_type * velocity;
      uint32_t effort_length;
      typedef double _effort_type;
      _effort_type st_effort;
      _effort_type * effort;

    JointState():
      header(),
      name_length(0), st_name(), name(nullptr),
      position_length(0), st_position(), position(nullptr),
      velocity_length(0), st_velocity(), velocity(nullptr),
      effort_length(0), st_effort(), effort(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->name_length);
      for (uint32_t i = 0; i < name_length; i++){
        ucdr_serialize_string(cdr, this->name[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->position_length);
      for (uint32_t i = 0; i < position_length; i++){
        ucdr_serialize_double(cdr, this->position[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->velocity_length);
      for (uint32_t i = 0; i < velocity_length; i++){
        ucdr_serialize_double(cdr, this->velocity[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->effort_length);
      for (uint32_t i = 0; i < effort_length; i++){
        ucdr_serialize_double(cdr, this->effort[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

      uint32_t name_lengthT;
      ucdr_deserialize_uint32_t(cdr, &name_lengthT);
      if(name_lengthT > this->name_length)
        this->name = (char**)realloc(this->name, name_lengthT * sizeof(char*));
      name_length = name_lengthT;
      for( uint32_t i = 0; i < name_length; i++){
        uint32_t st_name_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &st_name_str_len))
        {
            return false; // Failed to read string length
        }

        this->st_name = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->st_name[st_name_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, st_name_str_len);

        memcpy( &(this->name[i]), &(this->st_name), sizeof(char*));
      }
      uint32_t position_lengthT;
      ucdr_deserialize_uint32_t(cdr, &position_lengthT);
      if(position_lengthT > this->position_length)
        this->position = (double*)realloc(this->position, position_lengthT * sizeof(double));
      position_length = position_lengthT;
      for( uint32_t i = 0; i < position_length; i++){
        ucdr_deserialize_double(cdr, &this->st_position);

        memcpy( &(this->position[i]), &(this->st_position), sizeof(double));
      }
      uint32_t velocity_lengthT;
      ucdr_deserialize_uint32_t(cdr, &velocity_lengthT);
      if(velocity_lengthT > this->velocity_length)
        this->velocity = (double*)realloc(this->velocity, velocity_lengthT * sizeof(double));
      velocity_length = velocity_lengthT;
      for( uint32_t i = 0; i < velocity_length; i++){
        ucdr_deserialize_double(cdr, &this->st_velocity);

        memcpy( &(this->velocity[i]), &(this->st_velocity), sizeof(double));
      }
      uint32_t effort_lengthT;
      ucdr_deserialize_uint32_t(cdr, &effort_lengthT);
      if(effort_lengthT > this->effort_length)
        this->effort = (double*)realloc(this->effort, effort_lengthT * sizeof(double));
      effort_length = effort_lengthT;
      for( uint32_t i = 0; i < effort_length; i++){
        ucdr_deserialize_double(cdr, &this->st_effort);

        memcpy( &(this->effort[i]), &(this->st_effort), sizeof(double));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/JointState"; };
    const char* getMD5() override { return "RIHS01_a13ee3a330e346c9d87b5aa18d24e11690752bd33a0350f11c5882bc9179260e"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__JOINTSTATE_HPP_
