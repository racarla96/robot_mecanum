#ifndef GEOMETRY_MSGS__MSG__VELOCITYWITHCOVARIANCESTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__VELOCITYWITHCOVARIANCESTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/twist_with_covariance.hpp>

namespace geometry_msgs
{

namespace msg
{

  class VelocityWithCovarianceStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      const char* body_frame_id;
      const char* reference_frame_id;
      geometry_msgs::msg::TwistWithCovariance velocity;

    VelocityWithCovarianceStamped():
      header(),
      body_frame_id(""),
      reference_frame_id(""),
      velocity()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_string(cdr, this->body_frame_id);

        ucdr_serialize_string(cdr, this->reference_frame_id);

        this->velocity.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        uint32_t body_frame_id_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &body_frame_id_str_len))
        {
            return false; // Failed to read string length
        }

        this->body_frame_id = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->body_frame_id[body_frame_id_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, body_frame_id_str_len);

        uint32_t reference_frame_id_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &reference_frame_id_str_len))
        {
            return false; // Failed to read string length
        }

        this->reference_frame_id = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->reference_frame_id[reference_frame_id_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, reference_frame_id_str_len);

        this->velocity.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/VelocityWithCovarianceStamped"; };
    const char* getMD5() override { return "RIHS01_f0957be0a63943af8b24abcb20e4e1fc8b71368e872dbf802f87b8a2ca8e60a0"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__VELOCITYWITHCOVARIANCESTAMPED_HPP_
