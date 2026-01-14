// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from lidar_cluster_detection:msg/DetectedObject.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "lidar_cluster_detection/msg/detail/detected_object__rosidl_typesupport_introspection_c.h"
#include "lidar_cluster_detection/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "lidar_cluster_detection/msg/detail/detected_object__functions.h"
#include "lidar_cluster_detection/msg/detail/detected_object__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `kinematics_pose_with_covariance`
#include "geometry_msgs/msg/pose_with_covariance.h"
// Member `kinematics_pose_with_covariance`
#include "geometry_msgs/msg/detail/pose_with_covariance__rosidl_typesupport_introspection_c.h"
// Member `shape`
#include "lidar_cluster_detection/msg/shape.h"
// Member `shape`
#include "lidar_cluster_detection/msg/detail/shape__rosidl_typesupport_introspection_c.h"
// Member `classification`
#include "lidar_cluster_detection/msg/object_classification.h"
// Member `classification`
#include "lidar_cluster_detection/msg/detail/object_classification__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  lidar_cluster_detection__msg__DetectedObject__init(message_memory);
}

void DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_fini_function(void * message_memory)
{
  lidar_cluster_detection__msg__DetectedObject__fini(message_memory);
}

size_t DetectedObject__rosidl_typesupport_introspection_c__size_function__ObjectClassification__classification(
  const void * untyped_member)
{
  const lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (const lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  return member->size;
}

const void * DetectedObject__rosidl_typesupport_introspection_c__get_const_function__ObjectClassification__classification(
  const void * untyped_member, size_t index)
{
  const lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (const lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  return &member->data[index];
}

void * DetectedObject__rosidl_typesupport_introspection_c__get_function__ObjectClassification__classification(
  void * untyped_member, size_t index)
{
  lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  return &member->data[index];
}

bool DetectedObject__rosidl_typesupport_introspection_c__resize_function__ObjectClassification__classification(
  void * untyped_member, size_t size)
{
  lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  lidar_cluster_detection__msg__ObjectClassification__Sequence__fini(member);
  return lidar_cluster_detection__msg__ObjectClassification__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_member_array[5] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__DetectedObject, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "kinematics_pose_with_covariance",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__DetectedObject, kinematics_pose_with_covariance),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "shape",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__DetectedObject, shape),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "classification",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__DetectedObject, classification),  // bytes offset in struct
    NULL,  // default value
    DetectedObject__rosidl_typesupport_introspection_c__size_function__ObjectClassification__classification,  // size() function pointer
    DetectedObject__rosidl_typesupport_introspection_c__get_const_function__ObjectClassification__classification,  // get_const(index) function pointer
    DetectedObject__rosidl_typesupport_introspection_c__get_function__ObjectClassification__classification,  // get(index) function pointer
    DetectedObject__rosidl_typesupport_introspection_c__resize_function__ObjectClassification__classification  // resize(index) function pointer
  },
  {
    "existence_probability",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__DetectedObject, existence_probability),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_members = {
  "lidar_cluster_detection__msg",  // message namespace
  "DetectedObject",  // message name
  5,  // number of fields
  sizeof(lidar_cluster_detection__msg__DetectedObject),
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_member_array,  // message members
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_init_function,  // function to initialize message memory (memory has to be allocated)
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_type_support_handle = {
  0,
  &DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_lidar_cluster_detection
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, DetectedObject)() {
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, PoseWithCovariance)();
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, Shape)();
  DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, ObjectClassification)();
  if (!DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_type_support_handle.typesupport_identifier) {
    DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &DetectedObject__rosidl_typesupport_introspection_c__DetectedObject_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
