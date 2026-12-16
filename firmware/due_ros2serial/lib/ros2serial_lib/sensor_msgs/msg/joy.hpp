#ifndef SENSOR_MSGS__MSG__JOY_HPP_
#define SENSOR_MSGS__MSG__JOY_HPP_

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

  class Joy : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t axes_length;
      typedef float _axes_type;
      _axes_type st_axes;
      _axes_type * axes;
      uint32_t buttons_length;
      typedef int32_t _buttons_type;
      _buttons_type st_buttons;
      _buttons_type * buttons;

    Joy():
      header(),
      axes_length(0), st_axes(), axes(nullptr),
      buttons_length(0), st_buttons(), buttons(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->axes_length);
      for (uint32_t i = 0; i < axes_length; i++){
        ucdr_serialize_float(cdr, this->axes[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->buttons_length);
      for (uint32_t i = 0; i < buttons_length; i++){
        ucdr_serialize_int32_t(cdr, this->buttons[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

      uint32_t axes_lengthT;
      ucdr_deserialize_uint32_t(cdr, &axes_lengthT);
      if(axes_lengthT > this->axes_length)
        this->axes = (float*)realloc(this->axes, axes_lengthT * sizeof(float));
      axes_length = axes_lengthT;
      for( uint32_t i = 0; i < axes_length; i++){
        ucdr_deserialize_float(cdr, &this->st_axes);

        memcpy( &(this->axes[i]), &(this->st_axes), sizeof(float));
      }
      uint32_t buttons_lengthT;
      ucdr_deserialize_uint32_t(cdr, &buttons_lengthT);
      if(buttons_lengthT > this->buttons_length)
        this->buttons = (int32_t*)realloc(this->buttons, buttons_lengthT * sizeof(int32_t));
      buttons_length = buttons_lengthT;
      for( uint32_t i = 0; i < buttons_length; i++){
        ucdr_deserialize_int32_t(cdr, &this->st_buttons);

        memcpy( &(this->buttons[i]), &(this->st_buttons), sizeof(int32_t));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/Joy"; };
    const char* getMD5() override { return "RIHS01_0d356c79cad3401e35ffeb75a96a96e08be3ef896b8b83841d73e890989372c5"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__JOY_HPP_
