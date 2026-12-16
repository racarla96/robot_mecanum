#ifndef SENSOR_MSGS__MSG__JOYFEEDBACK_HPP_
#define SENSOR_MSGS__MSG__JOYFEEDBACK_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace sensor_msgs
{

namespace msg
{

  class JoyFeedback : public ros::Msg
  {
    public:
      uint8_t type;
      uint8_t id;
      float intensity;
      enum { TYPE_LED = 0 };
      enum { TYPE_RUMBLE = 1 };
      enum { TYPE_BUZZER = 2 };

    JoyFeedback():
      type(0),
      id(0),
      intensity(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint8_t(cdr, this->type);

        ucdr_serialize_uint8_t(cdr, this->id);

        ucdr_serialize_float(cdr, this->intensity);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint8_t(cdr, &this->type);

        ucdr_deserialize_uint8_t(cdr, &this->id);

        ucdr_deserialize_float(cdr, &this->intensity);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/JoyFeedback"; };
    const char* getMD5() override { return "RIHS01_231dd362f71d6fc08272770d07120ad5fe5874ce2dbac70109b28986834290cd"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__JOYFEEDBACK_HPP_
