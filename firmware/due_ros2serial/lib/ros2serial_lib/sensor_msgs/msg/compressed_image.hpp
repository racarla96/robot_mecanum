#ifndef SENSOR_MSGS__MSG__COMPRESSEDIMAGE_HPP_
#define SENSOR_MSGS__MSG__COMPRESSEDIMAGE_HPP_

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

  class CompressedImage : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      const char* format;
      uint32_t data_length;
      typedef uint8_t _data_type;
      _data_type st_data;
      _data_type * data;

    CompressedImage():
      header(),
      format(""),
      data_length(0), st_data(), data(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_string(cdr, this->format);

      ucdr_serialize_uint32_t(cdr, this->data_length);
      for (uint32_t i = 0; i < data_length; i++){
        ucdr_serialize_uint8_t(cdr, this->data[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        uint32_t format_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &format_str_len))
        {
            return false; // Failed to read string length
        }

        this->format = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->format[format_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, format_str_len);

      uint32_t data_lengthT;
      ucdr_deserialize_uint32_t(cdr, &data_lengthT);
      if(data_lengthT > this->data_length)
        this->data = (uint8_t*)realloc(this->data, data_lengthT * sizeof(uint8_t));
      data_length = data_lengthT;
      for( uint32_t i = 0; i < data_length; i++){
        ucdr_deserialize_uint8_t(cdr, &this->st_data);

        memcpy( &(this->data[i]), &(this->st_data), sizeof(uint8_t));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/CompressedImage"; };
    const char* getMD5() override { return "RIHS01_15640771531571185e2efc8a100baf923961a4d15d5569652e6cb6691e8e371a"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__COMPRESSEDIMAGE_HPP_
