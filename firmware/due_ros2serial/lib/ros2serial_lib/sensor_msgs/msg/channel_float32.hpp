#ifndef SENSOR_MSGS__MSG__CHANNELFLOAT32_HPP_
#define SENSOR_MSGS__MSG__CHANNELFLOAT32_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace sensor_msgs
{

namespace msg
{

  class ChannelFloat32 : public ros::Msg
  {
    public:
      const char* name;
      uint32_t values_length;
      typedef float _values_type;
      _values_type st_values;
      _values_type * values;

    ChannelFloat32():
      name(""),
      values_length(0), st_values(), values(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_string(cdr, this->name);

      ucdr_serialize_uint32_t(cdr, this->values_length);
      for (uint32_t i = 0; i < values_length; i++){
        ucdr_serialize_float(cdr, this->values[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        uint32_t name_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &name_str_len))
        {
            return false; // Failed to read string length
        }

        this->name = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->name[name_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, name_str_len);

      uint32_t values_lengthT;
      ucdr_deserialize_uint32_t(cdr, &values_lengthT);
      if(values_lengthT > this->values_length)
        this->values = (float*)realloc(this->values, values_lengthT * sizeof(float));
      values_length = values_lengthT;
      for( uint32_t i = 0; i < values_length; i++){
        ucdr_deserialize_float(cdr, &this->st_values);

        memcpy( &(this->values[i]), &(this->st_values), sizeof(float));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/ChannelFloat32"; };
    const char* getMD5() override { return "RIHS01_92665437ddf39346f4ba39ee32e648390605b633cc077d40f4bd4d7b58af6cd4"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__CHANNELFLOAT32_HPP_
