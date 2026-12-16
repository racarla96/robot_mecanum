#ifndef GEOMETRY_MSGS__MSG__WRENCHSTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__WRENCHSTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/wrench.hpp>

namespace geometry_msgs
{

namespace msg
{

  class WrenchStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::Wrench wrench;

    WrenchStamped():
      header(),
      wrench()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->wrench.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->wrench.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/WrenchStamped"; };
    const char* getMD5() override { return "RIHS01_8dc3deaf06b2ab281f9f9a742a8961c328ca7cec16e3fd6586d3a5c83fa78f77"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__WRENCHSTAMPED_HPP_
