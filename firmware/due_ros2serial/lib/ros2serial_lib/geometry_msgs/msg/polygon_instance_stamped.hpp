#ifndef GEOMETRY_MSGS__MSG__POLYGONINSTANCESTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__POLYGONINSTANCESTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/polygon_instance.hpp>

namespace geometry_msgs
{

namespace msg
{

  class PolygonInstanceStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      geometry_msgs::msg::PolygonInstance polygon;

    PolygonInstanceStamped():
      header(),
      polygon()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        this->polygon.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        this->polygon.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/PolygonInstanceStamped"; };
    const char* getMD5() override { return "RIHS01_802f37ea4398d7ce547936aab1fd278923716a13c63373887cd896957434ce2f"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POLYGONINSTANCESTAMPED_HPP_
