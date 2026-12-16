#ifndef SENSOR_MSGS__MSG__LASERSCAN_HPP_
#define SENSOR_MSGS__MSG__LASERSCAN_HPP_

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

  class LaserScan : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      float angle_min;
      float angle_max;
      float angle_increment;
      float time_increment;
      float scan_time;
      float range_min;
      float range_max;
      uint32_t ranges_length;
      typedef float _ranges_type;
      _ranges_type st_ranges;
      _ranges_type * ranges;
      uint32_t intensities_length;
      typedef float _intensities_type;
      _intensities_type st_intensities;
      _intensities_type * intensities;

    LaserScan():
      header(),
      angle_min(0),
      angle_max(0),
      angle_increment(0),
      time_increment(0),
      scan_time(0),
      range_min(0),
      range_max(0),
      ranges_length(0), st_ranges(), ranges(nullptr),
      intensities_length(0), st_intensities(), intensities(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_float(cdr, this->angle_min);

        ucdr_serialize_float(cdr, this->angle_max);

        ucdr_serialize_float(cdr, this->angle_increment);

        ucdr_serialize_float(cdr, this->time_increment);

        ucdr_serialize_float(cdr, this->scan_time);

        ucdr_serialize_float(cdr, this->range_min);

        ucdr_serialize_float(cdr, this->range_max);

      ucdr_serialize_uint32_t(cdr, this->ranges_length);
      for (uint32_t i = 0; i < ranges_length; i++){
        ucdr_serialize_float(cdr, this->ranges[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->intensities_length);
      for (uint32_t i = 0; i < intensities_length; i++){
        ucdr_serialize_float(cdr, this->intensities[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_float(cdr, &this->angle_min);

        ucdr_deserialize_float(cdr, &this->angle_max);

        ucdr_deserialize_float(cdr, &this->angle_increment);

        ucdr_deserialize_float(cdr, &this->time_increment);

        ucdr_deserialize_float(cdr, &this->scan_time);

        ucdr_deserialize_float(cdr, &this->range_min);

        ucdr_deserialize_float(cdr, &this->range_max);

      uint32_t ranges_lengthT;
      ucdr_deserialize_uint32_t(cdr, &ranges_lengthT);
      if(ranges_lengthT > this->ranges_length)
        this->ranges = (float*)realloc(this->ranges, ranges_lengthT * sizeof(float));
      ranges_length = ranges_lengthT;
      for( uint32_t i = 0; i < ranges_length; i++){
        ucdr_deserialize_float(cdr, &this->st_ranges);

        memcpy( &(this->ranges[i]), &(this->st_ranges), sizeof(float));
      }
      uint32_t intensities_lengthT;
      ucdr_deserialize_uint32_t(cdr, &intensities_lengthT);
      if(intensities_lengthT > this->intensities_length)
        this->intensities = (float*)realloc(this->intensities, intensities_lengthT * sizeof(float));
      intensities_length = intensities_lengthT;
      for( uint32_t i = 0; i < intensities_length; i++){
        ucdr_deserialize_float(cdr, &this->st_intensities);

        memcpy( &(this->intensities[i]), &(this->st_intensities), sizeof(float));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/LaserScan"; };
    const char* getMD5() override { return "RIHS01_64c191398013af96509d518dac71d5164f9382553fce5c1f8cca5be7924bd828"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__LASERSCAN_HPP_
