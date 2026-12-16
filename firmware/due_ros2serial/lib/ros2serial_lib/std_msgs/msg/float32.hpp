#ifndef STD_MSGS__MSG__FLOAT32_HPP_
#define STD_MSGS__MSG__FLOAT32_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Float32 : public ros::Msg
  {
    public:
      float data;

    Float32():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_float(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_float(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Float32"; };
    const char* getMD5() override { return "RIHS01_7170d3d8f841f7be3172ce5f4f59f3a4d7f63b0447e8b33327601ad64d83d6e2"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__FLOAT32_HPP_
