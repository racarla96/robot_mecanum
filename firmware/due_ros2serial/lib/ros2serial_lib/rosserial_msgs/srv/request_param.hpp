#ifndef ROSSERIAL_MSGS__SRV__REQUESTPARAM_HPP_
#define ROSSERIAL_MSGS__SRV__REQUESTPARAM_HPP_
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>

namespace rosserial_msgs
{

namespace srv
{

  static const char REQUESTPARAM[] = "rosserial_msgs/srv/RequestParam";

  class RequestParamRequest : public ros::Msg
  {
    public:
      const char* name;

    RequestParamRequest():
      name("")
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
        ucdr_serialize_string(cdr, this->name);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
        uint32_t name_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &name_str_len))
        {
            return false; // Failed to read string length
        }

        this->name = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->name[name_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, name_str_len);

        return true;
    }

    virtual const char * getType() override { return REQUESTPARAM; };
    const char* getMD5() override { return "RIHS01_1e6cf13a4f74d3d79876ce07a2fee3c69e001c551861531a8c298eee18390dad"; };

  };

  class RequestParamResponse : public ros::Msg
  {
    public:
      uint32_t ints_length;
      typedef int32_t _ints_type;
      _ints_type st_ints;
      _ints_type * ints;
      uint32_t floats_length;
      typedef float _floats_type;
      _floats_type st_floats;
      _floats_type * floats;
      uint32_t strings_length;
      typedef char* _strings_type;
      _strings_type st_strings;
      _strings_type * strings;

    RequestParamResponse():
      ints_length(0), st_ints(), ints(nullptr),
      floats_length(0), st_floats(), floats(nullptr),
      strings_length(0), st_strings(), strings(nullptr)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
      ucdr_serialize_uint32_t(cdr, this->ints_length);
      for (uint32_t i = 0; i < ints_length; i++){
        ucdr_serialize_int32_t(cdr, this->ints[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->floats_length);
      for (uint32_t i = 0; i < floats_length; i++){
        ucdr_serialize_float(cdr, this->floats[i]);

      }
      ucdr_serialize_uint32_t(cdr, this->strings_length);
      for (uint32_t i = 0; i < strings_length; i++){
        ucdr_serialize_string(cdr, this->strings[i]);

      }
        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
      uint32_t ints_lengthT;
      ucdr_deserialize_uint32_t(cdr, &ints_lengthT);
      if(ints_lengthT > this->ints_length)
        this->ints = (int32_t*)realloc(this->ints, ints_lengthT * sizeof(int32_t));
      ints_length = ints_lengthT;
      for( uint32_t i = 0; i < ints_length; i++){
        ucdr_deserialize_int32_t(cdr, &this->st_ints);

        memcpy( &(this->ints[i]), &(this->st_ints), sizeof(int32_t));
      }
      uint32_t floats_lengthT;
      ucdr_deserialize_uint32_t(cdr, &floats_lengthT);
      if(floats_lengthT > this->floats_length)
        this->floats = (float*)realloc(this->floats, floats_lengthT * sizeof(float));
      floats_length = floats_lengthT;
      for( uint32_t i = 0; i < floats_length; i++){
        ucdr_deserialize_float(cdr, &this->st_floats);

        memcpy( &(this->floats[i]), &(this->st_floats), sizeof(float));
      }
      uint32_t strings_lengthT;
      ucdr_deserialize_uint32_t(cdr, &strings_lengthT);
      if(strings_lengthT > this->strings_length)
        this->strings = (char**)realloc(this->strings, strings_lengthT * sizeof(char*));
      strings_length = strings_lengthT;
      for( uint32_t i = 0; i < strings_length; i++){
        uint32_t st_strings_str_len = 0;
        if (!ucdr_deserialize_uint32_t(cdr, &st_strings_str_len))
        {
            return false; // Failed to read string length
        }

        this->st_strings = reinterpret_cast<const char*>(cdr->iterator);
        // check that the string is null-terminated
        if (this->st_strings[st_strings_str_len-1]) {
            return false;
        }
        ucdr_advance_buffer(cdr, st_strings_str_len);

        memcpy( &(this->strings[i]), &(this->st_strings), sizeof(char*));
      }
        return true;
    }

    virtual const char * getType() override { return REQUESTPARAM; };
    const char* getMD5() override { return "RIHS01_1e6cf13a4f74d3d79876ce07a2fee3c69e001c551861531a8c298eee18390dad"; };

  };

  class RequestParam {
    public:
    typedef RequestParamRequest Request;
    typedef RequestParamResponse Response;
  };

} // namespace srv

} // namespace rosserial_msgs

#endif
