#ifndef STD_MSGS__MSG__FLOAT64_HPP_
#define STD_MSGS__MSG__FLOAT64_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class Float64 : public ros::Msg
  {
    public:
      double data;

    Float64():
      data(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_double(cdr, this->data);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_double(cdr, &this->data);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/Float64"; };
    const char* getMD5() override { return "RIHS01_705ba9c3d1a09df43737eb67095534de36fd426c0587779bda2bc51fe790182a"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__FLOAT64_HPP_
