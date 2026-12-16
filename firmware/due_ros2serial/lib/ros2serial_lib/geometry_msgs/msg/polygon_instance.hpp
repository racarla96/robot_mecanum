#ifndef GEOMETRY_MSGS__MSG__POLYGONINSTANCE_HPP_
#define GEOMETRY_MSGS__MSG__POLYGONINSTANCE_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <geometry_msgs/msg/polygon.hpp>

namespace geometry_msgs
{

namespace msg
{

  class PolygonInstance : public ros::Msg
  {
    public:
      geometry_msgs::msg::Polygon polygon;
      int64_t id;

    PolygonInstance():
      polygon(),
      id(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->polygon.cdr_serialize(cdr);

        ucdr_serialize_int64_t(cdr, this->id);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->polygon.cdr_deserialize(cdr);

        ucdr_deserialize_int64_t(cdr, &this->id);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/PolygonInstance"; };
    const char* getMD5() override { return "RIHS01_fa1cb3dc774329865258afef74f65b0553d487510c6d0f93ba38cc32d62ac0e5"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POLYGONINSTANCE_HPP_
