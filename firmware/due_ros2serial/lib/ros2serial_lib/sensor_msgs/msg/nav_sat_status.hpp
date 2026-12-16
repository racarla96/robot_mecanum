#ifndef SENSOR_MSGS__MSG__NAVSATSTATUS_HPP_
#define SENSOR_MSGS__MSG__NAVSATSTATUS_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace sensor_msgs
{

namespace msg
{

  class NavSatStatus : public ros::Msg
  {
    public:
      int8_t status;
      uint16_t service;
      enum { STATUS_UNKNOWN = -2 };
      enum { STATUS_NO_FIX = -1 };
      enum { STATUS_FIX = 0 };
      enum { STATUS_SBAS_FIX = 1 };
      enum { STATUS_GBAS_FIX = 2 };
      enum { SERVICE_UNKNOWN = 0 };
      enum { SERVICE_GPS = 1 };
      enum { SERVICE_GLONASS = 2 };
      enum { SERVICE_COMPASS = 4 };
      enum { SERVICE_GALILEO = 8 };

    NavSatStatus():
      status(0),
      service(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_int8_t(cdr, this->status);

        ucdr_serialize_uint16_t(cdr, this->service);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_int8_t(cdr, &this->status);

        ucdr_deserialize_uint16_t(cdr, &this->service);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/NavSatStatus"; };
    const char* getMD5() override { return "RIHS01_d1ed3befa628e09571bd273b888ba1c1fd187c9a5e0006b385d7e5e9095a3204"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__NAVSATSTATUS_HPP_
