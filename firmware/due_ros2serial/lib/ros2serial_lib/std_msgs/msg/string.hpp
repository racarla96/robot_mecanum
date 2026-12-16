#ifndef STD_MSGS__MSG__STRING_HPP_
#define STD_MSGS__MSG__STRING_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class String : public ros::Msg
  {
    public:
      const char* data;

    String():
      data("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_string(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        uint32_t data_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &data_str_len))
        {
            return false; // Failed to read string length
        }

        this->data = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->data[data_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, data_str_len);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/String"; };
    const char* getMD5() override { return "RIHS01_df668c740482bbd48fb39d76a70dfd4bd59db1288021743503259e948f6b1a18"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__STRING_HPP_
