#ifndef SENSOR_MSGS__MSG__CAMERAINFO_HPP_
#define SENSOR_MSGS__MSG__CAMERAINFO_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <sensor_msgs/msg/region_of_interest.hpp>

namespace sensor_msgs
{

namespace msg
{

  class CameraInfo : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t height;
      uint32_t width;
      const char* distortion_model;
      uint32_t d_length;
      typedef double _d_type;
      _d_type st_d;
      _d_type * d;
      double k[9];
      double r[9];
      double p[12];
      uint32_t binning_x;
      uint32_t binning_y;
      sensor_msgs::msg::RegionOfInterest roi;

    CameraInfo():
      header(),
      height(0),
      width(0),
      distortion_model(""),
      d_length(0), st_d(), d(nullptr),
      k(),
      r(),
      p(),
      binning_x(0),
      binning_y(0),
      roi()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_uint32_t(cdr, this->height);

        ucdr_serialize_uint32_t(cdr, this->width);

        ucdr_serialize_string(cdr, this->distortion_model);

      ucdr_serialize_uint32_t(cdr, this->d_length);
      for (uint32_t i = 0; i < d_length; i++){
        ucdr_serialize_double(cdr, this->d[i]);

      }
      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->k[i]);

      }
      for (uint32_t i = 0; i < 9; i++){
        ucdr_serialize_double(cdr, this->r[i]);

      }
      for (uint32_t i = 0; i < 12; i++){
        ucdr_serialize_double(cdr, this->p[i]);

      }
        ucdr_serialize_uint32_t(cdr, this->binning_x);

        ucdr_serialize_uint32_t(cdr, this->binning_y);

        this->roi.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_uint32_t(cdr, &this->height);

        ucdr_deserialize_uint32_t(cdr, &this->width);

        uint32_t distortion_model_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &distortion_model_str_len))
        {
            return false; // Failed to read string length
        }

        this->distortion_model = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->distortion_model[distortion_model_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, distortion_model_str_len);

      uint32_t d_lengthT;
      ucdr_deserialize_uint32_t(cdr, &d_lengthT);
      if(d_lengthT > this->d_length)
        this->d = (double*)realloc(this->d, d_lengthT * sizeof(double));
      d_length = d_lengthT;
      for( uint32_t i = 0; i < d_length; i++){
        ucdr_deserialize_double(cdr, &this->st_d);

        memcpy( &(this->d[i]), &(this->st_d), sizeof(double));
      }
      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->k[i]);

      }
      for( uint32_t i = 0; i < 9; i++){
        ucdr_deserialize_double(cdr, &this->r[i]);

      }
      for( uint32_t i = 0; i < 12; i++){
        ucdr_deserialize_double(cdr, &this->p[i]);

      }
        ucdr_deserialize_uint32_t(cdr, &this->binning_x);

        ucdr_deserialize_uint32_t(cdr, &this->binning_y);

        this->roi.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/CameraInfo"; };
    const char* getMD5() override { return "RIHS01_b3dfd68ff46c9d56c80fd3bd4ed22c7a4ddce8c8348f2f59c299e73118e7e275"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__CAMERAINFO_HPP_
