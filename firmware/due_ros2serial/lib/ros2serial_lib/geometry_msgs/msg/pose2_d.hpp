#ifndef GEOMETRY_MSGS__MSG__POSE2D_HPP_
#define GEOMETRY_MSGS__MSG__POSE2D_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace geometry_msgs
{

namespace msg
{

  class Pose2D : public ros::Msg
  {
    public:
      double x;
      double y;
      double theta;

    Pose2D():
      x(0),
      y(0),
      theta(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_double(cdr, this->x);

        ucdr_serialize_double(cdr, this->y);

        ucdr_serialize_double(cdr, this->theta);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_double(cdr, &this->x);

        ucdr_deserialize_double(cdr, &this->y);

        ucdr_deserialize_double(cdr, &this->theta);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/Pose2D"; };
    const char* getMD5() override { return "RIHS01_d68efa5b46e70f7b16ca23085474fdac5a44b638783ec42f661da64da4724ccc"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POSE2D_HPP_
