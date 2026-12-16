#ifndef STD_MSGS__MSG__CHAR_HPP_
#define STD_MSGS__MSG__CHAR_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Char : public ros::Msg
  {
    public:
      uint8_t data;

    Char():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint8_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint8_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Char"; };
    const char* getMD5() override { return "RIHS01_3ad2d04dd29ba19d04b16659afa3ccaedd691914b02a64e82e252f2fa6a586a9"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__CHAR_HPP_
