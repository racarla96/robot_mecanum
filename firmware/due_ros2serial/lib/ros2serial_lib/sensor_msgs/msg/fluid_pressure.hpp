#ifndef SENSOR_MSGS__MSG__FLUIDPRESSURE_HPP_
#define SENSOR_MSGS__MSG__FLUIDPRESSURE_HPP_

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

  class FluidPressure : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      double fluid_pressure;
      double variance;

    FluidPressure():
      header(),
      fluid_pressure(0),
      variance(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_double(cdr, this->fluid_pressure);

        ucdr_serialize_double(cdr, this->variance);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_double(cdr, &this->fluid_pressure);

        ucdr_deserialize_double(cdr, &this->variance);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/FluidPressure"; };
    const char* getMD5() override { return "RIHS01_22dfb2b145a0bd5a31a1ac3882a1b32148b51d9b2f3bab250290d66f3595bc32"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__FLUIDPRESSURE_HPP_
