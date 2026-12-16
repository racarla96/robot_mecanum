#ifndef BUILTIN_INTERFACES__MSG__DURATION_HPP_
#define BUILTIN_INTERFACES__MSG__DURATION_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace builtin_interfaces
{

namespace msg
{

  class Duration : public ros::Msg
  {
    public:
      int32_t sec;
      uint32_t nanosec;

    Duration():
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

    const char* getType() override { return "builtin_interfaces/msg/Duration"; };
    const char* getMD5() override { return "RIHS01_e8d009f659816f758b75334ee1a9ca5b5c0b859843261f14c7f937349599d93b"; };

  };

} // namespace msg

} // namespace builtin_interfaces

#endif // BUILTIN_INTERFACES__MSG__DURATION_HPP_
