#ifndef STD_MSGS__MSG__UINT8MULTIARRAY_HPP_
#define STD_MSGS__MSG__UINT8MULTIARRAY_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/multi_array_layout.hpp>

namespace std_msgs
{

namespace msg
{

  class UInt8MultiArray : public ros::Msg
  {
    public:
      std_msgs::msg::MultiArrayLayout layout;
      uint32_t data_length;
      typedef uint8_t _data_type;
      _data_type st_data;
      _data_type * data;

    UInt8MultiArray():
      layout(),
      data_length(0), st_data(), data(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->layout.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->data_length);
      for (uint32_t i = 0; i < data_length; i++){
        ucdr_serialize_uint8_t(cdr, this->data[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->layout.cdr_deserialize(cdr);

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

    const char* getType() override { return "std_msgs/msg/UInt8MultiArray"; };
    const char* getMD5() override { return "RIHS01_5687e861b8d307a5e48b7515467ae7a5fc2daf805bd0ce6d8e9e604bade9f385"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__UINT8MULTIARRAY_HPP_
