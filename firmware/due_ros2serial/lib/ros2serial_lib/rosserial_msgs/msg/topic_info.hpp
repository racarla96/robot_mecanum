#ifndef ROSSERIAL_MSGS__MSG__TOPICINFO_HPP_
#define ROSSERIAL_MSGS__MSG__TOPICINFO_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace rosserial_msgs
{

namespace msg
{

  class TopicInfo : public ros::Msg
  {
    public:
      uint16_t topic_id;
      const char* topic_name;
      const char* message_type;
      const char* md5sum;
      int32_t buffer_size;
      enum { ID_PUBLISHER = 0 };
      enum { ID_SUBSCRIBER = 1 };
      enum { ID_SERVICE_SERVER = 2 };
      enum { ID_SERVICE_CLIENT = 4 };
      enum { ID_PARAMETER_REQUEST = 6 };
      enum { ID_LOG = 7 };
      enum { ID_TIME = 10 };
      enum { ID_TX_STOP = 11 };

    TopicInfo():
      topic_id(0),
      topic_name(""),
      message_type(""),
      md5sum(""),
      buffer_size(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_uint16_t(cdr, this->topic_id);

        ucdr_serialize_string(cdr, this->topic_name);

        ucdr_serialize_string(cdr, this->message_type);

        ucdr_serialize_string(cdr, this->md5sum);

        ucdr_serialize_int32_t(cdr, this->buffer_size);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        ucdr_deserialize_uint16_t(cdr, &this->topic_id);

        uint32_t topic_name_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &topic_name_str_len))
        {
            return false; // Failed to read string length
        }

        this->topic_name = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->topic_name[topic_name_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, topic_name_str_len);

        uint32_t message_type_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &message_type_str_len))
        {
            return false; // Failed to read string length
        }

        this->message_type = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->message_type[message_type_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, message_type_str_len);

        uint32_t md5sum_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &md5sum_str_len))
        {
            return false; // Failed to read string length
        }

        this->md5sum = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->md5sum[md5sum_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, md5sum_str_len);

        ucdr_deserialize_int32_t(cdr, &this->buffer_size);

        return true;
    }

    const char* getType() override { return "rosserial_msgs/msg/TopicInfo"; };
    const char* getMD5() override { return "RIHS01_870cdacd7e4340072dbde0765e941e220dea8b3470cf67b96b940c1e7bcf6c9e"; };

  };

} // namespace msg

} // namespace rosserial_msgs

#endif // ROSSERIAL_MSGS__MSG__TOPICINFO_HPP_
