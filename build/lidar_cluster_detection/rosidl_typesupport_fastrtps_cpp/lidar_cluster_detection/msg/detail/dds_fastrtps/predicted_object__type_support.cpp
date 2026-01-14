// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from lidar_cluster_detection:msg/PredictedObject.idl
// generated code does not contain a copyright notice
#include "lidar_cluster_detection/msg/detail/predicted_object__rosidl_typesupport_fastrtps_cpp.hpp"
#include "lidar_cluster_detection/msg/detail/predicted_object__struct.hpp"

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
namespace unique_identifier_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const unique_identifier_msgs::msg::UUID &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  unique_identifier_msgs::msg::UUID &);
size_t get_serialized_size(
  const unique_identifier_msgs::msg::UUID &,
  size_t current_alignment);
size_t
max_serialized_size_UUID(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace unique_identifier_msgs

namespace lidar_cluster_detection
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const lidar_cluster_detection::msg::ObjectClassification &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  lidar_cluster_detection::msg::ObjectClassification &);
size_t get_serialized_size(
  const lidar_cluster_detection::msg::ObjectClassification &,
  size_t current_alignment);
size_t
max_serialized_size_ObjectClassification(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace lidar_cluster_detection

namespace geometry_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const geometry_msgs::msg::PoseWithCovariance &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  geometry_msgs::msg::PoseWithCovariance &);
size_t get_serialized_size(
  const geometry_msgs::msg::PoseWithCovariance &,
  size_t current_alignment);
size_t
max_serialized_size_PoseWithCovariance(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace geometry_msgs

namespace geometry_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const geometry_msgs::msg::TwistWithCovariance &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  geometry_msgs::msg::TwistWithCovariance &);
size_t get_serialized_size(
  const geometry_msgs::msg::TwistWithCovariance &,
  size_t current_alignment);
size_t
max_serialized_size_TwistWithCovariance(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace geometry_msgs

namespace lidar_cluster_detection
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const lidar_cluster_detection::msg::PredictedPath &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  lidar_cluster_detection::msg::PredictedPath &);
size_t get_serialized_size(
  const lidar_cluster_detection::msg::PredictedPath &,
  size_t current_alignment);
size_t
max_serialized_size_PredictedPath(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace lidar_cluster_detection

namespace lidar_cluster_detection
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const lidar_cluster_detection::msg::Shape &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  lidar_cluster_detection::msg::Shape &);
size_t get_serialized_size(
  const lidar_cluster_detection::msg::Shape &,
  size_t current_alignment);
size_t
max_serialized_size_Shape(
  bool & full_bounded,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace lidar_cluster_detection


namespace lidar_cluster_detection
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
cdr_serialize(
  const lidar_cluster_detection::msg::PredictedObject & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: object_id
  unique_identifier_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.object_id,
    cdr);
  // Member: existence_probability
  cdr << ros_message.existence_probability;
  // Member: classification
  {
    size_t size = ros_message.classification.size();
    cdr << static_cast<uint32_t>(size);
    for (size_t i = 0; i < size; i++) {
      lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_serialize(
        ros_message.classification[i],
        cdr);
    }
  }
  // Member: kinematics_pose_with_covariance
  geometry_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.kinematics_pose_with_covariance,
    cdr);
  // Member: kinematics_twist_with_covariance
  geometry_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.kinematics_twist_with_covariance,
    cdr);
  // Member: kinematics_predicted_paths
  {
    size_t size = ros_message.kinematics_predicted_paths.size();
    cdr << static_cast<uint32_t>(size);
    for (size_t i = 0; i < size; i++) {
      lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_serialize(
        ros_message.kinematics_predicted_paths[i],
        cdr);
    }
  }
  // Member: shape
  lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.shape,
    cdr);
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  lidar_cluster_detection::msg::PredictedObject & ros_message)
{
  // Member: object_id
  unique_identifier_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.object_id);

  // Member: existence_probability
  cdr >> ros_message.existence_probability;

  // Member: classification
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);
    ros_message.classification.resize(size);
    for (size_t i = 0; i < size; i++) {
      lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_deserialize(
        cdr, ros_message.classification[i]);
    }
  }

  // Member: kinematics_pose_with_covariance
  geometry_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.kinematics_pose_with_covariance);

  // Member: kinematics_twist_with_covariance
  geometry_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.kinematics_twist_with_covariance);

  // Member: kinematics_predicted_paths
  {
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);
    ros_message.kinematics_predicted_paths.resize(size);
    for (size_t i = 0; i < size; i++) {
      lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_deserialize(
        cdr, ros_message.kinematics_predicted_paths[i]);
    }
  }

  // Member: shape
  lidar_cluster_detection::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.shape);

  return true;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
get_serialized_size(
  const lidar_cluster_detection::msg::PredictedObject & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: object_id

  current_alignment +=
    unique_identifier_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.object_id, current_alignment);
  // Member: existence_probability
  {
    size_t item_size = sizeof(ros_message.existence_probability);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: classification
  {
    size_t array_size = ros_message.classification.size();

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        lidar_cluster_detection::msg::typesupport_fastrtps_cpp::get_serialized_size(
        ros_message.classification[index], current_alignment);
    }
  }
  // Member: kinematics_pose_with_covariance

  current_alignment +=
    geometry_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.kinematics_pose_with_covariance, current_alignment);
  // Member: kinematics_twist_with_covariance

  current_alignment +=
    geometry_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.kinematics_twist_with_covariance, current_alignment);
  // Member: kinematics_predicted_paths
  {
    size_t array_size = ros_message.kinematics_predicted_paths.size();

    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        lidar_cluster_detection::msg::typesupport_fastrtps_cpp::get_serialized_size(
        ros_message.kinematics_predicted_paths[index], current_alignment);
    }
  }
  // Member: shape

  current_alignment +=
    lidar_cluster_detection::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.shape, current_alignment);

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_lidar_cluster_detection
max_serialized_size_PredictedObject(
  bool & full_bounded,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;
  (void)full_bounded;


  // Member: object_id
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        unique_identifier_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_UUID(
        full_bounded, current_alignment);
    }
  }

  // Member: existence_probability
  {
    size_t array_size = 1;

    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: classification
  {
    size_t array_size = 0;
    full_bounded = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        lidar_cluster_detection::msg::typesupport_fastrtps_cpp::max_serialized_size_ObjectClassification(
        full_bounded, current_alignment);
    }
  }

  // Member: kinematics_pose_with_covariance
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        geometry_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_PoseWithCovariance(
        full_bounded, current_alignment);
    }
  }

  // Member: kinematics_twist_with_covariance
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        geometry_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_TwistWithCovariance(
        full_bounded, current_alignment);
    }
  }

  // Member: kinematics_predicted_paths
  {
    size_t array_size = 0;
    full_bounded = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        lidar_cluster_detection::msg::typesupport_fastrtps_cpp::max_serialized_size_PredictedPath(
        full_bounded, current_alignment);
    }
  }

  // Member: shape
  {
    size_t array_size = 1;


    for (size_t index = 0; index < array_size; ++index) {
      current_alignment +=
        lidar_cluster_detection::msg::typesupport_fastrtps_cpp::max_serialized_size_Shape(
        full_bounded, current_alignment);
    }
  }

  return current_alignment - initial_alignment;
}

static bool _PredictedObject__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const lidar_cluster_detection::msg::PredictedObject *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _PredictedObject__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<lidar_cluster_detection::msg::PredictedObject *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _PredictedObject__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const lidar_cluster_detection::msg::PredictedObject *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _PredictedObject__max_serialized_size(bool & full_bounded)
{
  return max_serialized_size_PredictedObject(full_bounded, 0);
}

static message_type_support_callbacks_t _PredictedObject__callbacks = {
  "lidar_cluster_detection::msg",
  "PredictedObject",
  _PredictedObject__cdr_serialize,
  _PredictedObject__cdr_deserialize,
  _PredictedObject__get_serialized_size,
  _PredictedObject__max_serialized_size
};

static rosidl_message_type_support_t _PredictedObject__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_PredictedObject__callbacks,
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
get_message_type_support_handle<lidar_cluster_detection::msg::PredictedObject>()
{
  return &lidar_cluster_detection::msg::typesupport_fastrtps_cpp::_PredictedObject__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, lidar_cluster_detection, msg, PredictedObject)() {
  return &lidar_cluster_detection::msg::typesupport_fastrtps_cpp::_PredictedObject__handle;
}

#ifdef __cplusplus
}
#endif
