#ifndef SENSOR_MSGS__MSG__RELATIVEHUMIDITY_HPP_
#define SENSOR_MSGS__MSG__RELATIVEHUMIDITY_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>

namespace sensor_msgs
{

namespace msg
{

  class RelativeHumidity : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      double relative_humidity;
      double variance;

    RelativeHumidity():
      header(),
      relative_humidity(0),
      variance(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_double(cdr, this->relative_humidity);

        ucdr_serialize_double(cdr, this->variance);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_double(cdr, &this->relative_humidity);

        ucdr_deserialize_double(cdr, &this->variance);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/RelativeHumidity"; };
    const char* getMD5() override { return "RIHS01_8687c99b4fb393cb2e545e407b5ea7fd0b5d8960bcd849a0f86c544740138839"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__RELATIVEHUMIDITY_HPP_
