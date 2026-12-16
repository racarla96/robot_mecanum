#ifndef GEOMETRY_MSGS__MSG__TRANSFORMSTAMPED_HPP_
#define GEOMETRY_MSGS__MSG__TRANSFORMSTAMPED_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/header.hpp>
#include <geometry_msgs/msg/transform.hpp>

namespace geometry_msgs
{

namespace msg
{

  class TransformStamped : public ros::Msg
  {
    public:
      std_msgs::msg::Header header;
      const char* child_frame_id;
      geometry_msgs::msg::Transform transform;

    TransformStamped():
      header(),
      child_frame_id(""),
      transform()
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        this->header.cdr_serialize(cdr);

        ucdr_serialize_string(cdr, this->child_frame_id);

        this->transform.cdr_serialize(cdr);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        this->header.cdr_deserialize(cdr);

        uint32_t child_frame_id_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &child_frame_id_str_len))
        {
            return false; // Failed to read string length
        }

        this->child_frame_id = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->child_frame_id[child_frame_id_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, child_frame_id_str_len);

        this->transform.cdr_deserialize(cdr);

        return true;
    }

    const char* getType() override { return "geometry_msgs/msg/TransformStamped"; };
    const char* getMD5() override { return "RIHS01_0a241f87d04668d94099cbb5ba11691d5ad32c2f29682e4eb5653424bd275206"; };

  };

} // namespace msg

} // namespace geometry_msgs

#endif // GEOMETRY_MSGS__MSG__TRANSFORMSTAMPED_HPP_
