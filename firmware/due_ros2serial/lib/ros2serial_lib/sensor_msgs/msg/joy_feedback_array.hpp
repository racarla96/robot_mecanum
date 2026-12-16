#ifndef SENSOR_MSGS__MSG__JOYFEEDBACKARRAY_HPP_
#define SENSOR_MSGS__MSG__JOYFEEDBACKARRAY_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <sensor_msgs/msg/joy_feedback.hpp>

namespace sensor_msgs
{

namespace msg
{

  class JoyFeedbackArray : public ros::Msg
  {
    public:
      uint32_t array_length;
      typedef sensor_msgs::msg::JoyFeedback _array_type;
      _array_type st_array;
      _array_type * array;

    JoyFeedbackArray():
      array_length(0), st_array(), array(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
      ucdr_serialize_uint32_t(cdr, this->array_length);
      for (uint32_t i = 0; i < array_length; i++){
        this->array[i].cdr_serialize(cdr);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
      uint32_t array_lengthT;
      ucdr_deserialize_uint32_t(cdr, &array_lengthT);
      if(array_lengthT > this->array_length)
        this->array = (sensor_msgs::msg::JoyFeedback*)realloc(this->array, array_lengthT * sizeof(sensor_msgs::msg::JoyFeedback));
      array_length = array_lengthT;
      for( uint32_t i = 0; i < array_length; i++){
        this->st_array.cdr_deserialize(cdr);

        memcpy( &(this->array[i]), &(this->st_array), sizeof(sensor_msgs::msg::JoyFeedback));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/JoyFeedbackArray"; };
    const char* getMD5() override { return "RIHS01_3287c32e1b688cae04555e465443df3cca7dae76ee4ebf85c4658d585037bcaa"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__JOYFEEDBACKARRAY_HPP_
