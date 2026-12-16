#ifndef STD_MSGS__MSG__UINT32_HPP_
#define STD_MSGS__MSG__UINT32_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class UInt32 : public ros::Msg
  {
    public:
      uint32_t data;

    UInt32():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint32_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint32_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/UInt32"; };
    const char* getMD5() override { return "RIHS01_a5c874829b752bc5fa190024b0ad76f578cc278271e855c7d02a818b3516fb4a"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__UINT32_HPP_
