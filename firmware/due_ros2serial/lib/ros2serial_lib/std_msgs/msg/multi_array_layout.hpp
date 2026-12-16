#ifndef STD_MSGS__MSG__MULTIARRAYLAYOUT_HPP_
#define STD_MSGS__MSG__MULTIARRAYLAYOUT_HPP_

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ros/msg.h>
#include <ucdr/microcdr.h>
#include <std_msgs/msg/multi_array_dimension.hpp>

namespace std_msgs
{

namespace msg
{

  class MultiArrayLayout : public ros::Msg
  {
    public:
      uint32_t dim_length;
      typedef std_msgs::msg::MultiArrayDimension _dim_type;
      _dim_type st_dim;
      _dim_type * dim;
      uint32_t data_offset;

    MultiArrayLayout():
      dim_length(0), st_dim(), dim(nullptr),
      data_offset(0)
    {
    }

    bool cdr_serialize(ucdrBuffer* cdr) const override
    {
      ucdr_serialize_uint32_t(cdr, this->dim_length);
      for (uint32_t i = 0; i < dim_length; i++){
        this->dim[i].cdr_serialize(cdr);

      }
        ucdr_serialize_uint32_t(cdr, this->data_offset);

        return true;
    }

    bool cdr_deserialize(ucdrBuffer* cdr) override
    {
      uint32_t dim_lengthT;
      ucdr_deserialize_uint32_t(cdr, &dim_lengthT);
      if(dim_lengthT > this->dim_length)
        this->dim = (std_msgs::msg::MultiArrayDimension*)realloc(this->dim, dim_lengthT * sizeof(std_msgs::msg::MultiArrayDimension));
      dim_length = dim_lengthT;
      for( uint32_t i = 0; i < dim_length; i++){
        this->st_dim.cdr_deserialize(cdr);

        memcpy( &(this->dim[i]), &(this->st_dim), sizeof(std_msgs::msg::MultiArrayDimension));
      }
        ucdr_deserialize_uint32_t(cdr, &this->data_offset);

        return true;
    }

    const char* getType() override { return "std_msgs/msg/MultiArrayLayout"; };
    const char* getMD5() override { return "RIHS01_4c66e6f78e740ac103a94cf63259f968e48c617e7699e829b63c21a5cb50dac6"; };

  };

} // namespace msg

} // namespace std_msgs

#endif // STD_MSGS__MSG__MULTIARRAYLAYOUT_HPP_
