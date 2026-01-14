// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from lidar_cluster_detection:msg/DetectedObject.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "lidar_cluster_detection/msg/detail/detected_object__struct.hpp"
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

void DetectedObject_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) lidar_cluster_detection::msg::DetectedObject(_init);
}

void DetectedObject_fini_function(void * message_memory)
{
  auto typed_message = static_cast<lidar_cluster_detection::msg::DetectedObject *>(message_memory);
  typed_message->~DetectedObject();
}

size_t size_function__DetectedObject__classification(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<lidar_cluster_detection::msg::ObjectClassification> *>(untyped_member);
  return member->size();
}

const void * get_const_function__DetectedObject__classification(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<lidar_cluster_detection::msg::ObjectClassification> *>(untyped_member);
  return &member[index];
}

void * get_function__DetectedObject__classification(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<lidar_cluster_detection::msg::ObjectClassification> *>(untyped_member);
  return &member[index];
}

void resize_function__DetectedObject__classification(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<lidar_cluster_detection::msg::ObjectClassification> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember DetectedObject_message_member_array[5] = {
  {
    "header",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<std_msgs::msg::Header>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::DetectedObject, header),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "kinematics_pose_with_covariance",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<geometry_msgs::msg::PoseWithCovariance>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::DetectedObject, kinematics_pose_with_covariance),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "shape",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<lidar_cluster_detection::msg::Shape>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::DetectedObject, shape),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "classification",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<lidar_cluster_detection::msg::ObjectClassification>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::DetectedObject, classification),  // bytes offset in struct
    nullptr,  // default value
    size_function__DetectedObject__classification,  // size() function pointer
    get_const_function__DetectedObject__classification,  // get_const(index) function pointer
    get_function__DetectedObject__classification,  // get(index) function pointer
    resize_function__DetectedObject__classification  // resize(index) function pointer
  },
  {
    "existence_probability",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection::msg::DetectedObject, existence_probability),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers DetectedObject_message_members = {
  "lidar_cluster_detection::msg",  // message namespace
  "DetectedObject",  // message name
  5,  // number of fields
  sizeof(lidar_cluster_detection::msg::DetectedObject),
  DetectedObject_message_member_array,  // message members
  DetectedObject_init_function,  // function to initialize message memory (memory has to be allocated)
  DetectedObject_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t DetectedObject_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &DetectedObject_message_members,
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
get_message_type_support_handle<lidar_cluster_detection::msg::DetectedObject>()
{
  return &::lidar_cluster_detection::msg::rosidl_typesupport_introspection_cpp::DetectedObject_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, lidar_cluster_detection, msg, DetectedObject)() {
  return &::lidar_cluster_detection::msg::rosidl_typesupport_introspection_cpp::DetectedObject_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
