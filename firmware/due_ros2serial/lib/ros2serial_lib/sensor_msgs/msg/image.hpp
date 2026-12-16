#ifndef SENSOR_MSGS__MSG__IMAGE_HPP_
#define SENSOR_MSGS__MSG__IMAGE_HPP_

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

  class Image : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t height;
      uint32_t width;
      const char* encoding;
      uint8_t is_bigendian;
      uint32_t step;
      uint32_t data_length;
      typedef uint8_t _data_type;
      _data_type st_data;
      _data_type * data;

    Image():
      header(),
      height(0),
      width(0),
      encoding(""),
      is_bigendian(0),
      step(0),
      data_length(0), st_data(), data(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_uint32_t(cdr, this->height);

        ucdr_serialize_uint32_t(cdr, this->width);

        ucdr_serialize_string(cdr, this->encoding);

        ucdr_serialize_uint8_t(cdr, this->is_bigendian);

        ucdr_serialize_uint32_t(cdr, this->step);

      ucdr_serialize_uint32_t(cdr, this->data_length);
      for (uint32_t i = 0; i < data_length; i++){
        ucdr_serialize_uint8_t(cdr, this->data[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_uint32_t(cdr, &this->height);

        ucdr_deserialize_uint32_t(cdr, &this->width);

        uint32_t encoding_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &encoding_str_len))
        {
            return false; // Failed to read string length
        }

        this->encoding = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->encoding[encoding_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, encoding_str_len);

        ucdr_deserialize_uint8_t(cdr, &this->is_bigendian);

        ucdr_deserialize_uint32_t(cdr, &this->step);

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

    const char* getType() override { return "sensor_msgs/msg/Image"; };
    const char* getMD5() override { return "RIHS01_d31d41a9a4c4bc8eae9be757b0beed306564f7526c88ea6a4588fb9582527d47"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__IMAGE_HPP_
