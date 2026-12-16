#ifndef STD_MSGS__MSG__BYTE_HPP_
#define STD_MSGS__MSG__BYTE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Byte : public ros::Msg
  {
    public:
      int8_t data;

    Byte():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_int8_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_int8_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Byte"; };
    const char* getMD5() override { return "RIHS01_41e1a3345f73fe93ede006da826a6ee274af23dd4653976ff249b0f44e3e798f"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__BYTE_HPP_
