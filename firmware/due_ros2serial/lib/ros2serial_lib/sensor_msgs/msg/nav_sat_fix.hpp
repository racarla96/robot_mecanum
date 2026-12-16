#ifndef SENSOR_MSGS__MSG__NAVSATFIX_HPP_
#define SENSOR_MSGS__MSG__NAVSATFIX_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <sensor_msgs/msg/nav_sat_status.hpp>

namespace sensor_msgs
{

namespace msg
{

  class NavSatFix : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      sensor_msgs::msg::NavSatStatus status;
      double latitude;
      double longitude;
      double altitude;
      double position_covariance[9];
      uint8_t position_covariance_type;
      enum { COVARIANCE_TYPE_UNKNOWN = 0 };
      enum { COVARIANCE_TYPE_APPROXIMATED = 1 };
      enum { COVARIANCE_TYPE_DIAGONAL_KNOWN = 2 };
      enum { COVARIANCE_TYPE_KNOWN = 3 };

    NavSatFix():
      header(),
      status(),
      latitude(0),
      longitude(0),
      altitude(0),
      position_covariance(),
      position_covariance_type(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->status.cdr_serialize(cdr);

        ucdr_serialize_double(cdr, this->latitude);

        ucdr_serialize_double(cdr, this->longitude);

        ucdr_serialize_double(cdr, this->altitude);

      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->position_covariance[i]);

      }
        ucdr_serialize_uint8_t(cdr, this->position_covariance_type);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->status.cdr_deserialize(cdr);

        ucdr_deserialize_double(cdr, &this->latitude);

        ucdr_deserialize_double(cdr, &this->longitude);

        ucdr_deserialize_double(cdr, &this->altitude);

      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->position_covariance[i]);

      }
        ucdr_deserialize_uint8_t(cdr, &this->position_covariance_type);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/NavSatFix"; };
    const char* getMD5() override { return "RIHS01_62223ab3fe210a15976021da7afddc9e200dc9ec75231c1b6a557fc598a65404"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__NAVSATFIX_HPP_
