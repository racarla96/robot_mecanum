#ifndef STD_MSGS__MSG__INT16_HPP_
#define STD_MSGS__MSG__INT16_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Int16 : public ros::Msg
  {
    public:
      int16_t data;

    Int16():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_int16_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_int16_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Int16"; };
    const char* getMD5() override { return "RIHS01_1dcc3464e47c288a55f943a389d337cdb06804de3f5cd7a266b0de718eee17e5"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__INT16_HPP_
