#ifndef SENSOR_MSGS__MSG__LASERECHO_HPP_
#define SENSOR_MSGS__MSG__LASERECHO_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace sensor_msgs
{

namespace msg
{

  class LaserEcho : public ros::Msg
  {
    public:
      uint32_t echoes_length;
      typedef float _echoes_type;
      _echoes_type st_echoes;
      _echoes_type * echoes;

    LaserEcho():
      echoes_length(0), st_echoes(), echoes(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
      ucdr_serialize_uint32_t(cdr, this->echoes_length);
      for (uint32_t i = 0; i < echoes_length; i++){
        ucdr_serialize_float(cdr, this->echoes[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
      uint32_t echoes_lengthT;
      ucdr_deserialize_uint32_t(cdr, &echoes_lengthT);
      if(echoes_lengthT > this->echoes_length)
        this->echoes = (float*)realloc(this->echoes, echoes_lengthT * sizeof(float));
      echoes_length = echoes_lengthT;
      for( uint32_t i = 0; i < echoes_length; i++){
        ucdr_deserialize_float(cdr, &this->st_echoes);

        memcpy( &(this->echoes[i]), &(this->st_echoes), sizeof(float));
      }
        return true;
    }

    const char* getType() override { return "sensor_msgs/msg/LaserEcho"; };
    const char* getMD5() override { return "RIHS01_0fbc05a0db7d37fe52c0f0375356db55da0046f7ef5bd27ca6b34bd0582bc952"; };

  };

} // namespace msg

} // namespace sensor_msgs

#endif // SENSOR_MSGS__MSG__LASERECHO_HPP_
