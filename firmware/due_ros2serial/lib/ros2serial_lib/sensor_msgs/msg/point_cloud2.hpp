#ifndef SENSOR_MSGS__MSG__POINTCLOUD2_HPP_
#define SENSOR_MSGS__MSG__POINTCLOUD2_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <sensor_msgs/msg/point_field.hpp>

namespace sensor_msgs
{

namespace msg
{

  class PointCloud2 : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      uint32_t height;
      uint32_t width;
      uint32_t fields_length;
      typedef sensor_msgs::msg::PointField _fields_type;
      _fields_type st_fields;
      _fields_type * fields;
      bool is_bigendian;
      uint32_t point_step;
      uint32_t row_step;
      uint32_t data_length;
      typedef uint8_t _data_type;
      _data_type st_data;
      _data_type * data;
      bool is_dense;

    PointCloud2():
      header(),
      height(0),
      width(0),
      fields_length(0), st_fields(), fields(nullptr),
      is_bigendian(0),
      point_step(0),
      row_step(0),
      data_length(0), st_data(), data(nullptr),
      is_dense(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_uint32_t(cdr, this->height);

        ucdr_serialize_uint32_t(cdr, this->width);

      ucdr_serialize_uint32_t(cdr, this->fields_length);
      for (uint32_t i = 0; i < fields_length; i++){
        this->fields[i].cdr_serialize(cdr);

      }
        ucdr_serialize_bool(cdr, this->is_bigendian);

        ucdr_serialize_uint32_t(cdr, this->point_step);

        ucdr_serialize_uint32_t(cdr, this->row_step);

      ucdr_serialize_uint32_t(cdr, this->data_length);
      for (uint32_t i = 0; i < data_length; i++){
        ucdr_serialize_uint8_t(cdr, this->data[i]);

      }
        ucdr_serialize_bool(cdr, this->is_dense);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        ucdr_deserialize_uint32_t(cdr, &this->height);

        ucdr_deserialize_uint32_t(cdr, &this->width);

      uint32_t fields_lengthT;
      ucdr_deserialize_uint32_t(cdr, &fields_lengthT);
      if(fields_lengthT > this->fields_length)
        this->fields = (sensor_msgs::msg::PointField*)realloc(this->fields, fields_lengthT * sizeof(sensor_msgs::msg::PointField));
      fields_length = fields_lengthT;
      for( uint32_t i = 0; i < fields_length; i++){
        this->st_fields.cdr_deserialize(cdr);

        memcpy( &(this->fields[i]), &(this->st_fields), sizeof(sensor_msgs::msg::PointField));
      }
        ucdr_deserialize_bool(cdr, &this->is_bigendian);

        ucdr_deserialize_uint32_t(cdr, &this->point_step);

        ucdr_deserialize_uint32_t(cdr, &this->row_step);

      uint32_t data_lengthT;
      ucdr_deserialize_uint32_t(cdr, &data_lengthT);
      if(data_lengthT > this->data_length)
        this->data = (uint8_t*)realloc(this->data, data_lengthT * sizeof(uint8_t));
      data_length = data_lengthT;
      for( uint32_t i = 0; i < data_length; i++){
        ucdr_deserialize_uint8_t(cdr, &this->st_data);

        memcpy( &(this->data[i]), &(this->st_data), sizeof(uint8_t));
      }
        ucdr_deserialize_bool(cdr, &this->is_dense);

        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/PointCloud2"; };
    const char* getMD5() override { return "RIHS01_9198cabf7da3796ae6fe19c4cb3bdd3525492988c70522628af5daa124bae2b5"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__POINTCLOUD2_HPP_
