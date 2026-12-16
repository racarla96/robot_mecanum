#ifndef SENSOR_MSGS__MSG__TIMEREFERENCE_HPP_
#define SENSOR_MSGS__MSG__TIMEREFERENCE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <builtin_interfaces/msg/time.hpp>

namespace sensor_msgs
{

namespace msg
{

  class TimeReference : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      builtin_interfaces::msg::Time time_ref;
      const char* source;

    TimeReference():
      header(),
      time_ref(),
      source("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->time_ref.cdr_serialize(cdr);

        ucdr_serialize_string(cdr, this->source);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->time_ref.cdr_deserialize(cdr);

        uint32_t source_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &source_str_len))
        {
            return false; // Failed to read string length
        }

        this->source = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->source[source_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, source_str_len);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/TimeReference"; };
    const char* getMD5() override { return "RIHS01_dd66e84cf40bbb5d5a40472e6ecf2675a031334d4c426abdb2ad41801a8efc99"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__TIMEREFERENCE_HPP_
