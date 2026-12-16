#ifndef ROSSERIAL_MSGS__MSG__LOG_HPP_
#define ROSSERIAL_MSGS__MSG__LOG_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace rosserial_msgs
{

namespace msg
{

  class Log : public ros::Msg
  {
    public:
      uint8_t level;
      const char* msg;
      enum { ROSDEBUG = 0 };
      enum { INFO = 1 };
      enum { WARN = 2 };
      enum { ERROR = 3 };
      enum { FATAL = 4 };

    Log():
      level(0),
      msg("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint8_t(cdr, this->level);

        ucdr_serialize_string(cdr, this->msg);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint8_t(cdr, &this->level);

        uint32_t msg_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &msg_str_len))
        {
            return false; // Failed to read string length
        }

        this->msg = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->msg[msg_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, msg_str_len);

        return true;
    }

    const char* getType() override { return "rosserial_msgs/msg/Log"; };
    const char* getMD5() override { return "RIHS01_ad578b38175af6e604f5ac909681ee06876551d0c15a801a60bbd41e99fc5c22"; };

  };

} // namespace msg

} // namespace rosserial_msgs

#endif // ROSSERIAL_MSGS__MSG__LOG_HPP_
