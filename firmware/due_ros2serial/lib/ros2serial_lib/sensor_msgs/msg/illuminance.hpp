#ifndef SENSOR_MSGS__MSG__ILLUMINANCE_HPP_
#define SENSOR_MSGS__MSG__ILLUMINANCE_HPP_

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

  class Illuminance : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      double illuminance;
      double variance;

    Illuminance():
      header(),
      illuminance(0),
      variance(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_double(cdr, this->illuminance);

        ucdr_serialize_double(cdr, this->variance);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_double(cdr, &this->illuminance);

        ucdr_deserialize_double(cdr, &this->variance);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/Illuminance"; };
    const char* getMD5() override { return "RIHS01_b954b25f452fcf81a91c9c2a7e3b3fd85c4c873d452aecb3cfd8fd1da732a22d"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__ILLUMINANCE_HPP_
