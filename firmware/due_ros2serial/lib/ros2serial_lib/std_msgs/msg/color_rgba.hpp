#ifndef STD_MSGS__MSG__COLORRGBA_HPP_
#define STD_MSGS__MSG__COLORRGBA_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace std_msgs
{

namespace msg
{

  class ColorRGBA : public ros::Msg
  {
    public:
      float r;
      float g;
      float b;
      float a;

    ColorRGBA():
      r(0),
      g(0),
      b(0),
      a(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_float(cdr, this->r);

        ucdr_serialize_float(cdr, this->g);

        ucdr_serialize_float(cdr, this->b);

        ucdr_serialize_float(cdr, this->a);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_float(cdr, &this->r);

        ucdr_deserialize_float(cdr, &this->g);

        ucdr_deserialize_float(cdr, &this->b);

        ucdr_deserialize_float(cdr, &this->a);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/ColorRGBA"; };
    const char* getMD5() override { return "RIHS01_77a7a5b9ae477306097665106e0413ba74440245b1f3d0c6d6405fe5c7813fe8"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__COLORRGBA_HPP_
