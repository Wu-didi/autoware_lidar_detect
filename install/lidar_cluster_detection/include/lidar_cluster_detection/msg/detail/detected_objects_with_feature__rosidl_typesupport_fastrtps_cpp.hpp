// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObjectsWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS_WITH_FEATURE__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS_WITH_FEATURE__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "lidar_cluster_detection/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "lidar_cluster_detection/msg/detail/detected_objects_with_feature__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

namespace lidar_cluster_detection
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
cdr_serialize(
  const lidar_cluster_detection::msg::DetectedObjectsWithFeature & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  lidar_cluster_detection::msg::DetectedObjectsWithFeature & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
get_serialized_size(
  const lidar_cluster_detection::msg::DetectedObjectsWithFeature & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
max_serialized_size_DetectedObjectsWithFeature(
  bool & full_bounded,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace lidar_cluster_detection

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, lidar_cluster_detection, msg, DetectedObjectsWithFeature)();

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS_WITH_FEATURE__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
