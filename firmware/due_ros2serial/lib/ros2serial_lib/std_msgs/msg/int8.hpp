#ifndef STD_MSGS__MSG__INT8_HPP_
#define STD_MSGS__MSG__INT8_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Int8 : public ros::Msg
  {
    public:
      int8_t data;

    Int8():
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

    const char* getType() override { return "std_msgs/msg/Int8"; };
    const char* getMD5() override { return "RIHS01_26525065a403d972cb672f0777e333f0c799ad444ae5fcd79e43d1e73bd0f440"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__INT8_HPP_
