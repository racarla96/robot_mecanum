#ifndef STD_MSGS__MSG__UINT64MULTIARRAY_HPP_
#define STD_MSGS__MSG__UINT64MULTIARRAY_HPP_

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

  class UInt64MultiArray : public ros::Msg
  {
    public:
      std_msgs::msg::MultiArrayLayout layout;
      uint32_t data_length;
      typedef uint64_t _data_type;
      _data_type st_data;
      _data_type * data;

    UInt64MultiArray():
      layout(),
      data_length(0), st_data(), data(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->layout.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->data_length);
      for (uint32_t i = 0; i < data_length; i++){
        ucdr_serialize_uint64_t(cdr, this->data[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->layout.cdr_deserialize(cdr);

      uint32_t data_lengthT;
      ucdr_deserialize_uint32_t(cdr, &data_lengthT);
      if(data_lengthT > this->data_length)
        this->data = (uint64_t*)realloc(this->data, data_lengthT * sizeof(uint64_t));
      data_length = data_lengthT;
      for( uint32_t i = 0; i < data_length; i++){
        ucdr_deserialize_uint64_t(cdr, &this->st_data);

        memcpy( &(this->data[i]), &(this->st_data), sizeof(uint64_t));
      }
        return true;
    }

    const char* getType() override { return "std_msgs/msg/UInt64MultiArray"; };
    const char* getMD5() override { return "RIHS01_fc1c685c2f76bdc6983da025cb25d2db5fb5157b059e300f6d957d86f981b366"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__UINT64MULTIARRAY_HPP_
