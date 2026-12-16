#ifndef STD_MSGS__MSG__EMPTY_HPP_
#define STD_MSGS__MSG__EMPTY_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Empty : public ros::Msg
  {
    public:

    Empty()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        return true;
    }

    const char* getType() override { return "std_msgs/msg/Empty"; };
    const char* getMD5() override { return "RIHS01_20b625256f32d5dbc0d04fee44f43c41e51c70d3502f84b4a08e7a9c26a96312"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__EMPTY_HPP_
