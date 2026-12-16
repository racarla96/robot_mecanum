#ifndef STD_MSGS__MSG__BOOL_HPP_
#define STD_MSGS__MSG__BOOL_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Bool : public ros::Msg
  {
    public:
      bool data;

    Bool():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_bool(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_bool(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Bool"; };
    const char* getMD5() override { return "RIHS01_feb91e995ff9ebd09c0cb3d2aed18b11077585839fb5db80193b62d74528f6c9"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__BOOL_HPP_
