#ifndef BUILTIN_INTERFACES__MSG__TIME_HPP_
#define BUILTIN_INTERFACES__MSG__TIME_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace builtin_interfaces
{

namespace msg
{

  class Time : public ros::Msg
  {
    public:
      int32_t sec;
      uint32_t nanosec;

    Time():
      sec(0),
      nanosec(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_int32_t(cdr, this->sec);

        ucdr_serialize_uint32_t(cdr, this->nanosec);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_int32_t(cdr, &this->sec);

        ucdr_deserialize_uint32_t(cdr, &this->nanosec);

        return true;
    }

    const char* getType() override { return "builtin_interfaces/msg/Time"; };
    const char* getMD5() override { return "RIHS01_b106235e25a4c5ed35098aa0a61a3ee9c9b18d197f398b0e4206cea9acf9c197"; };

  };

} // namespace msg

} // namespace builtin_interfaces

#endif // BUILTIN_INTERFACES__MSG__TIME_HPP_
