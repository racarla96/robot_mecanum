#ifndef STD_MSGS__MSG__UINT64_HPP_
#define STD_MSGS__MSG__UINT64_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class UInt64 : public ros::Msg
  {
    public:
      uint64_t data;

    UInt64():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint64_t(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint64_t(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/UInt64"; };
    const char* getMD5() override { return "RIHS01_fbdc52018fc13755dce18024d1a671c856aa8b4aaf63adfb095b608f98e8c943"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__UINT64_HPP_
