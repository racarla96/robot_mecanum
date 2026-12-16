#ifndef STD_MSGS__MSG__UINT8_HPP_
#define STD_MSGS__MSG__UINT8_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class UInt8 : public ros::Msg
  {
    public:
      uint8_t data;

    UInt8():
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

    const char* getType() override { return "std_msgs/msg/UInt8"; };
    const char* getMD5() override { return "RIHS01_6138bd83d8c3569cb80a667db03cfc1629f529fee79d944c39c34e352e72f010"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__UINT8_HPP_
