#ifndef SENSOR_MSGS__SRV__SETCAMERAINFO_HPP_
#define SENSOR_MSGS__SRV__SETCAMERAINFO_HPP_
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include "sensor_msgs/msg/camera_info.h"

namespace sensor_msgs
{

namespace srv
{

  static const char SETCAMERAINFO[] = "sensor_msgs/srv/SetCameraInfo";

  class SetCameraInfoRequest : public ros::Msg
  {
    public:
      sensor_msgs::msg::CameraInfo camera_info;

    SetCameraInfoRequest():
      camera_info()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->camera_info.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->camera_info.cdr_deserialize(cdr);

        return true;
    }

    virtual const char * getType() override { return SETCAMERAINFO; };
    const char* getMD5() override { return "RIHS01_27dc5497730fdb6930e66cb879c210e31a83022acc5bbc999f24f55286029f87"; };

  };

  class SetCameraInfoResponse : public ros::Msg
  {
    public:
      bool success;
      const char* status_message;

    SetCameraInfoResponse():
      success(0),
      status_message("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_bool(cdr, this->success);

        ucdr_serialize_string(cdr, this->status_message);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_bool(cdr, &this->success);

        uint32_t status_message_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &status_message_str_len))
        {
            return false; // Failed to read string length
        }

        this->status_message = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->status_message[status_message_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, status_message_str_len);

        return true;
    }

    virtual const char * getType() override { return SETCAMERAINFO; };
    const char* getMD5() override { return "RIHS01_4db6d7df20cdcdc05430945e76fa58e1eab1285c15f31d26fad76e2c1b10299c"; };

  };

  class SetCameraInfo {
    public:
    typedef SetCameraInfoRequest Request;
    typedef SetCameraInfoResponse Response;
  };

} // namespace srv

} // namespace sensor_msgs

#endif
