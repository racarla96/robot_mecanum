#ifndef STD_MSGS__MSG__INT64_HPP_
#define STD_MSGS__MSG__INT64_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Int64 : public ros::Msg
  {
    public:
      int64_t data;

    Int64():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_int64_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_int64_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Int64"; };
    const char* getMD5() override { return "RIHS01_8cd1048c2f186b6bd9a92472dc1ce51723c0833a221e2b7aecfff111774f4b49"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__INT64_HPP_
