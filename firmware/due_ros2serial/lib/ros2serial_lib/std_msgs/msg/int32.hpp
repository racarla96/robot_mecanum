#ifndef STD_MSGS__MSG__INT32_HPP_
#define STD_MSGS__MSG__INT32_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Int32 : public ros::Msg
  {
    public:
      int32_t data;

    Int32():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_int32_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_int32_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Int32"; };
    const char* getMD5() override { return "RIHS01_b6578ded3c58c626cfe8d1a6fb6e04f706f97e9f03d2727c9ff4e74b1cef0deb"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__INT32_HPP_
