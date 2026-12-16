#ifndef SENSOR_MSGS__MSG__POINTFIELD_HPP_
#define SENSOR_MSGS__MSG__POINTFIELD_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace sensor_msgs
{

namespace msg
{

  class PointField : public ros::Msg
  {
    public:
      const char* name;
      uint32_t offset;
      uint8_t datatype;
      uint32_t count;
      enum { INT8 = 1 };
      enum { UINT8 = 2 };
      enum { INT16 = 3 };
      enum { UINT16 = 4 };
      enum { INT32 = 5 };
      enum { UINT32 = 6 };
      enum { FLOAT32 = 7 };
      enum { FLOAT64 = 8 };

    PointField():
      name(""),
      offset(0),
      datatype(0),
      count(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_string(cdr, this->name);

        ucdr_serialize_uint32_t(cdr, this->offset);

        ucdr_serialize_uint8_t(cdr, this->datatype);

        ucdr_serialize_uint32_t(cdr, this->count);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        uint32_t name_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &name_str_len))
        {
            return false; // Failed to read string length
        }

        this->name = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->name[name_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, name_str_len);

        ucdr_deserialize_uint32_t(cdr, &this->offset);

        ucdr_deserialize_uint8_t(cdr, &this->datatype);

        ucdr_deserialize_uint32_t(cdr, &this->count);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/PointField"; };
    const char* getMD5() override { return "RIHS01_5c6a4750728c2bcfbbf7037225b20b02d4429634732146b742dee1726637ef01"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__POINTFIELD_HPP_
