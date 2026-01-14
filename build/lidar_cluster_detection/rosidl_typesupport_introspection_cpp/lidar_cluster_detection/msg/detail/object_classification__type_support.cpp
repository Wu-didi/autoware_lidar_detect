// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from lidar_cluster_detection:msg/ObjectClassification.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "lidar_cluster_detection/msg/detail/object_classification__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace lidar_cluster_detection
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void ObjectClassification_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) lidar_cluster_detection::msg::ObjectClassification(_init);
}

void ObjectClassification_fini_function(void * message_memory)
{
  auto typed_message = static_cast<lidar_cluster_detection::msg::ObjectClassification *>(message_memory);
  typed_message->~ObjectClassification();
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember ObjectClassification_message_member_array[2] = {
  {
    "label",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::ObjectClassification, label),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "probability",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::ObjectClassification, probability),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers ObjectClassification_message_members = {
  "lidar_cluster_detection::msg",  // message namespace
  "ObjectClassification",  // message name
  2,  // number of fields
  sizeof(lidar_cluster_detection::msg::ObjectClassification),
  ObjectClassification_message_member_array,  // message members
  ObjectClassification_init_function,  // function to initialize message memory (memory has to be allocated)
  ObjectClassification_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t ObjectClassification_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &ObjectClassification_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace lidar_cluster_detection


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<lidar_cluster_detection::msg::ObjectClassification>()
{
  return &::lidar_cluster_detection::msg::rosidl_typesupport_introspection_cpp::ObjectClassification_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, lidar_cluster_detection, msg, ObjectClassification)() {
  return &::lidar_cluster_detection::msg::rosidl_typesupport_introspection_cpp::ObjectClassification_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
