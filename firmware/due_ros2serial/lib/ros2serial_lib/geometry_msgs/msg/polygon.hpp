#ifndef GEOMETRY_MSGS__MSG__POLYGON_HPP_
#define GEOMETRY_MSGS__MSG__POLYGON_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/point32.hpp>

namespace geometry_msgs
{

namespace msg
{

  class Polygon : public ros::Msg
  {
    public:
      uint32_t points_length;
      typedef geometry_msgs::msg::Point32 _points_type;
      _points_type st_points;
      _points_type * points;

    Polygon():
      points_length(0), st_points(), points(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
      ucdr_serialize_uint32_t(cdr, this->points_length);
      for (uint32_t i = 0; i < points_length; i++){
        this->points[i].cdr_serialize(cdr);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
      uint32_t points_lengthT;
      ucdr_deserialize_uint32_t(cdr, &points_lengthT);
      if(points_lengthT > this->points_length)
        this->points = (geometry_msgs::msg::Point32*)realloc(this->points, points_lengthT * sizeof(geometry_msgs::msg::Point32));
      points_length = points_lengthT;
      for( uint32_t i = 0; i < points_length; i++){
        this->st_points.cdr_deserialize(cdr);

        memcpy( &(this->points[i]), &(this->st_points), sizeof(geometry_msgs::msg::Point32));
      }
        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Polygon"; };
    const char* getMD5() override { return "RIHS01_3782f9f0bf044964d692d6c017d705e37611afb1f0bf6a9dee248a7dda0f784a"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POLYGON_HPP_
