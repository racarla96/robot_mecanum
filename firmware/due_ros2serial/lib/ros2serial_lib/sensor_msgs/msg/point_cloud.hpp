#ifndef SENSOR_MSGS__MSG__POINTCLOUD_HPP_
#define SENSOR_MSGS__MSG__POINTCLOUD_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/point32.hpp>
#include <sensor_msgs/msg/channel_float32.hpp>

namespace sensor_msgs
{

namespace msg
{

  class PointCloud : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t points_length;
      typedef geometry_msgs::msg::Point32 _points_type;
      _points_type st_points;
      _points_type * points;
      uint32_t channels_length;
      typedef sensor_msgs::msg::ChannelFloat32 _channels_type;
      _channels_type st_channels;
      _channels_type * channels;

    PointCloud():
      header(),
      points_length(0), st_points(), points(nullptr),
      channels_length(0), st_channels(), channels(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

      ucdr_serialize_uint32_t(cdr, this->points_length);
      for (uint32_t i = 0; i < points_length; i++){
        this->points[i].cdr_serialize(cdr);

      }
      ucdr_serialize_uint32_t(cdr, this->channels_length);
      for (uint32_t i = 0; i < channels_length; i++){
        this->channels[i].cdr_serialize(cdr);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

      uint32_t points_lengthT;
      ucdr_deserialize_uint32_t(cdr, &points_lengthT);
      if(points_lengthT > this->points_length)
        this->points = (geometry_msgs::msg::Point32*)realloc(this->points, points_lengthT * sizeof(geometry_msgs::msg::Point32));
      points_length = points_lengthT;
      for( uint32_t i = 0; i < points_length; i++){
        this->st_points.cdr_deserialize(cdr);

        memcpy( &(this->points[i]), &(this->st_points), sizeof(geometry_msgs::msg::Point32));
      }
      uint32_t channels_lengthT;
      ucdr_deserialize_uint32_t(cdr, &channels_lengthT);
      if(channels_lengthT > this->channels_length)
        this->channels = (sensor_msgs::msg::ChannelFloat32*)realloc(this->channels, channels_lengthT * sizeof(sensor_msgs::msg::ChannelFloat32));
      channels_length = channels_lengthT;
      for( uint32_t i = 0; i < channels_length; i++){
        this->st_channels.cdr_deserialize(cdr);

        memcpy( &(this->channels[i]), &(this->st_channels), sizeof(sensor_msgs::msg::ChannelFloat32));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/PointCloud"; };
    const char* getMD5() override { return "RIHS01_614593df71d3c2b9bd4604a71b750fd218f0d65c045ea988b713719455a65b3b"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__POINTCLOUD_HPP_
