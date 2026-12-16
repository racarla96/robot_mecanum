#ifndef STD_MSGS__MSG__HEADER_HPP_
#define STD_MSGS__MSG__HEADER_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <builtin_interfaces/msg/time.hpp>

namespace std_msgs
{

namespace msg
{

  class Header : public ros::Msg
  {
    public:
      builtin_interfaces::msg::Time stamp;
      const char* frame_id;

    Header():
      stamp(),
      frame_id("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->stamp.cdr_serialize(cdr);

        ucdr_serialize_string(cdr, this->frame_id);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->stamp.cdr_deserialize(cdr);

        uint32_t frame_id_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &frame_id_str_len))
        {
            return false; // Failed to read string length
        }

        this->frame_id = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->frame_id[frame_id_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, frame_id_str_len);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Header"; };
    const char* getMD5() override { return "RIHS01_f49fb3ae2cf070f793645ff749683ac6b06203e41c891e17701b1cb597ce6a01"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__HEADER_HPP_
