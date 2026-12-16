#ifndef STD_MSGS__MSG__MULTIARRAYDIMENSION_HPP_
#define STD_MSGS__MSG__MULTIARRAYDIMENSION_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class MultiArrayDimension : public ros::Msg
  {
    public:
      const char* label;
      uint32_t size;
      uint32_t stride;

    MultiArrayDimension():
      label(""),
      size(0),
      stride(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_string(cdr, this->label);

        ucdr_serialize_uint32_t(cdr, this->size);

        ucdr_serialize_uint32_t(cdr, this->stride);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        uint32_t label_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &label_str_len))
        {
            return false; // Failed to read string length
        }

        this->label = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->label[label_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, label_str_len);

        ucdr_deserialize_uint32_t(cdr, &this->size);

        ucdr_deserialize_uint32_t(cdr, &this->stride);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/MultiArrayDimension"; };
    const char* getMD5() override { return "RIHS01_5e773a60a4c7fc8a54985f307c7837aa2994252a126c301957a24e31282c9cbe"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__MULTIARRAYDIMENSION_HPP_
