#ifndef GEOMETRY_MSGS__MSG__POSEARRAY_HPP_
#define GEOMETRY_MSGS__MSG__POSEARRAY_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/pose.hpp>

namespace geometry_msgs
{

namespace msg
{

  class PoseArray : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t poses_length;
      typedef geometry_msgs::msg::Pose _poses_type;
      _poses_type st_poses;
      _poses_type * poses;

    PoseArray():
      header(),
      poses_length(0), st_poses(), poses(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->poses_length);
      for (uint32_t i = 0; i < poses_length; i++){
        this->poses[i].cdr_serialize(cdr);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

      uint32_t poses_lengthT;
      ucdr_deserialize_uint32_t(cdr, &poses_lengthT);
      if(poses_lengthT > this->poses_length)
        this->poses = (geometry_msgs::msg::Pose*)realloc(this->poses, poses_lengthT * sizeof(geometry_msgs::msg::Pose));
      poses_length = poses_lengthT;
      for( uint32_t i = 0; i < poses_length; i++){
        this->st_poses.cdr_deserialize(cdr);

        memcpy( &(this->poses[i]), &(this->st_poses), sizeof(geometry_msgs::msg::Pose));
      }
        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/PoseArray"; };
    const char* getMD5() override { return "RIHS01_af0cc36d190e104d546d168d6b39df04fa4b4ccecf59cb4c9ed328d3d5004aa0"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__POSEARRAY_HPP_
