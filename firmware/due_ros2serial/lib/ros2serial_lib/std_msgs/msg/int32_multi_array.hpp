#ifndef STD_MSGS__MSG__INT32MULTIARRAY_HPP_
#define STD_MSGS__MSG__INT32MULTIARRAY_HPP_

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

  class Int32MultiArray : public ros::Msg
  {
    public:
      std_msgs::msg::MultiArrayLayout layout;
      uint32_t data_length;
      typedef int32_t _data_type;
      _data_type st_data;
      _data_type * data;

    Int32MultiArray():
      layout(),
      data_length(0), st_data(), data(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->layout.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->data_length);
      for (uint32_t i = 0; i < data_length; i++){
        ucdr_serialize_int32_t(cdr, this->data[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->layout.cdr_deserialize(cdr);

      uint32_t data_lengthT;
      ucdr_deserialize_uint32_t(cdr, &data_lengthT);
      if(data_lengthT > this->data_length)
        this->data = (int32_t*)realloc(this->data, data_lengthT * sizeof(int32_t));
      data_length = data_lengthT;
      for( uint32_t i = 0; i < data_length; i++){
        ucdr_deserialize_int32_t(cdr, &this->st_data);

        memcpy( &(this->data[i]), &(this->st_data), sizeof(int32_t));
      }
        return true;
    }

    const char* getType() override { return "std_msgs/msg/Int32MultiArray"; };
    const char* getMD5() override { return "RIHS01_84a7346323525d1b4dfca899df3820f245e54009dac5a6b69217d14fdefd1701"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__INT32MULTIARRAY_HPP_
