#ifndef STD_MSGS__MSG__UINT16_HPP_
#define STD_MSGS__MSG__UINT16_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class UInt16 : public ros::Msg
  {
    public:
      uint16_t data;

    UInt16():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint16_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint16_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/UInt16"; };
    const char* getMD5() override { return "RIHS01_08a406e4b022bc22e907f985d6a9e9dd1d4fbecae573549cf49350113e7757b1"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__UINT16_HPP_
