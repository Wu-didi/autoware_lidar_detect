// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice
#include "lidar_cluster_detection/msg/detail/detected_object_with_feature__rosidl_typesupport_fastrtps_cpp.hpp"
#include "lidar_cluster_detection/msg/detail/detected_object_with_feature__struct.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace lidar_cluster_detection
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const lidar_cluster_detection::msg::DetectedObject &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  lidar_cluster_detection::msg::DetectedObject &);
size_t get_serialized_size(
  const lidar_cluster_detection::msg::DetectedObject &,
  size_t current_alignment);
size_t
max_serialized_size_DetectedObject(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace lidar_cluster_detection

namespace sensor_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const sensor_msgs::msg::PointCloud2 &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  sensor_msgs::msg::PointCloud2 &);
size_t get_serialized_size(
  const sensor_msgs::msg::PointCloud2 &,
  size_t current_alignment);
size_t
max_serialized_size_PointCloud2(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace sensor_msgs


namespace lidar_cluster_detection
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
cdr_serialize(
  const lidar_cluster_detection::msg::DetectedObjectWithFeature & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: object
  lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.object,
    cdr);
  // Member: feature
  sensor_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.feature,
    cdr);
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  lidar_cluster_detection::msg::DetectedObjectWithFeature & ros_message)
{
  // Member: object
  lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.object);

  // Member: feature
  sensor_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.feature);

  return true;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
get_serialized_size(
  const lidar_cluster_detection::msg::DetectedObjectWithFeature & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: object

  current_alignment +=
    lidar_cluster_detection::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.object, current_alignment);
  // Member: feature

  current_alignment +=
    sensor_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.feature, current_alignment);

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
max_serialized_size_DetectedObjectWithFeature(
  bool & full_bounded,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;
  (void)full_bounded;


  // Member: object
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        lidar_cluster_detection::msg::typesupport_fastrtps_cpp::max_serialized_size_DetectedObject(
        full_bounded, current_alignment);
    }
  }

  // Member: feature
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        sensor_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_PointCloud2(
        full_bounded, current_alignment);
    }
  }

  return current_alignment - initial_alignment;
}

static bool _DetectedObjectWithFeature__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const lidar_cluster_detection::msg::DetectedObjectWithFeature *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _DetectedObjectWithFeature__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<lidar_cluster_detection::msg::DetectedObjectWithFeature *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _DetectedObjectWithFeature__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const lidar_cluster_detection::msg::DetectedObjectWithFeature *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _DetectedObjectWithFeature__max_serialized_size(bool & full_bounded)
{
  return max_serialized_size_DetectedObjectWithFeature(full_bounded, 0);
}

static message_type_support_callbacks_t _DetectedObjectWithFeature__callbacks = {
  "lidar_cluster_detection::msg",
  "DetectedObjectWithFeature",
  _DetectedObjectWithFeature__cdr_serialize,
  _DetectedObjectWithFeature__cdr_deserialize,
  _DetectedObjectWithFeature__get_serialized_size,
  _DetectedObjectWithFeature__max_serialized_size
};

static rosidl_message_type_support_t _DetectedObjectWithFeature__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_DetectedObjectWithFeature__callbacks,
  get_message_typesupport_handle_function,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace lidar_cluster_detection

namespace rosidl_typesupport_fastrtps_cpp
{

template<>
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_lidar_cluster_detection
const rosidl_message_type_support_t *
get_message_type_support_handle<lidar_cluster_detection::msg::DetectedObjectWithFeature>()
{
  return &lidar_cluster_detection::msg::typesupport_fastrtps_cpp::_DetectedObjectWithFeature__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, lidar_cluster_detection, msg, DetectedObjectWithFeature)() {
  return &lidar_cluster_detection::msg::typesupport_fastrtps_cpp::_DetectedObjectWithFeature__handle;
}

#ifdef __cplusplus
}
#endif
