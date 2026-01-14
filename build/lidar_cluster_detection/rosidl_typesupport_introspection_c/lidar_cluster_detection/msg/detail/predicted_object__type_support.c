// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from lidar_cluster_detection:msg/PredictedObject.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "lidar_cluster_detection/msg/detail/predicted_object__rosidl_typesupport_introspection_c.h"
#include "lidar_cluster_detection/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "lidar_cluster_detection/msg/detail/predicted_object__functions.h"
#include "lidar_cluster_detection/msg/detail/predicted_object__struct.h"


// Include directives for member types
// Member `object_id`
#include "unique_identifier_msgs/msg/uuid.h"
// Member `object_id`
#include "unique_identifier_msgs/msg/detail/uuid__rosidl_typesupport_introspection_c.h"
// Member `classification`
#include "lidar_cluster_detection/msg/object_classification.h"
// Member `classification`
#include "lidar_cluster_detection/msg/detail/object_classification__rosidl_typesupport_introspection_c.h"
// Member `kinematics_pose_with_covariance`
#include "geometry_msgs/msg/pose_with_covariance.h"
// Member `kinematics_pose_with_covariance`
#include "geometry_msgs/msg/detail/pose_with_covariance__rosidl_typesupport_introspection_c.h"
// Member `kinematics_twist_with_covariance`
#include "geometry_msgs/msg/twist_with_covariance.h"
// Member `kinematics_twist_with_covariance`
#include "geometry_msgs/msg/detail/twist_with_covariance__rosidl_typesupport_introspection_c.h"
// Member `kinematics_predicted_paths`
#include "lidar_cluster_detection/msg/predicted_path.h"
// Member `kinematics_predicted_paths`
#include "lidar_cluster_detection/msg/detail/predicted_path__rosidl_typesupport_introspection_c.h"
// Member `shape`
#include "lidar_cluster_detection/msg/shape.h"
// Member `shape`
#include "lidar_cluster_detection/msg/detail/shape__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  lidar_cluster_detection__msg__PredictedObject__init(message_memory);
}

void PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_fini_function(void * message_memory)
{
  lidar_cluster_detection__msg__PredictedObject__fini(message_memory);
}

size_t PredictedObject__rosidl_typesupport_introspection_c__size_function__ObjectClassification__classification(
  const void * untyped_member)
{
  const lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (const lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  return member->size;
}

const void * PredictedObject__rosidl_typesupport_introspection_c__get_const_function__ObjectClassification__classification(
  const void * untyped_member, size_t index)
{
  const lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (const lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  return &member->data[index];
}

void * PredictedObject__rosidl_typesupport_introspection_c__get_function__ObjectClassification__classification(
  void * untyped_member, size_t index)
{
  lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  return &member->data[index];
}

bool PredictedObject__rosidl_typesupport_introspection_c__resize_function__ObjectClassification__classification(
  void * untyped_member, size_t size)
{
  lidar_cluster_detection__msg__ObjectClassification__Sequence * member =
    (lidar_cluster_detection__msg__ObjectClassification__Sequence *)(untyped_member);
  lidar_cluster_detection__msg__ObjectClassification__Sequence__fini(member);
  return lidar_cluster_detection__msg__ObjectClassification__Sequence__init(member, size);
}

size_t PredictedObject__rosidl_typesupport_introspection_c__size_function__PredictedPath__kinematics_predicted_paths(
  const void * untyped_member)
{
  const lidar_cluster_detection__msg__PredictedPath__Sequence * member =
    (const lidar_cluster_detection__msg__PredictedPath__Sequence *)(untyped_member);
  return member->size;
}

const void * PredictedObject__rosidl_typesupport_introspection_c__get_const_function__PredictedPath__kinematics_predicted_paths(
  const void * untyped_member, size_t index)
{
  const lidar_cluster_detection__msg__PredictedPath__Sequence * member =
    (const lidar_cluster_detection__msg__PredictedPath__Sequence *)(untyped_member);
  return &member->data[index];
}

void * PredictedObject__rosidl_typesupport_introspection_c__get_function__PredictedPath__kinematics_predicted_paths(
  void * untyped_member, size_t index)
{
  lidar_cluster_detection__msg__PredictedPath__Sequence * member =
    (lidar_cluster_detection__msg__PredictedPath__Sequence *)(untyped_member);
  return &member->data[index];
}

bool PredictedObject__rosidl_typesupport_introspection_c__resize_function__PredictedPath__kinematics_predicted_paths(
  void * untyped_member, size_t size)
{
  lidar_cluster_detection__msg__PredictedPath__Sequence * member =
    (lidar_cluster_detection__msg__PredictedPath__Sequence *)(untyped_member);
  lidar_cluster_detection__msg__PredictedPath__Sequence__fini(member);
  return lidar_cluster_detection__msg__PredictedPath__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[7] = {
  {
    "object_id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__PredictedObject, object_id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "existence_probability",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__PredictedObject, existence_probability),  // bytes offset in struct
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
    offsetof(lidar_cluster_detection__msg__PredictedObject, classification),  // bytes offset in struct
    NULL,  // default value
    PredictedObject__rosidl_typesupport_introspection_c__size_function__ObjectClassification__classification,  // size() function pointer
    PredictedObject__rosidl_typesupport_introspection_c__get_const_function__ObjectClassification__classification,  // get_const(index) function pointer
    PredictedObject__rosidl_typesupport_introspection_c__get_function__ObjectClassification__classification,  // get(index) function pointer
    PredictedObject__rosidl_typesupport_introspection_c__resize_function__ObjectClassification__classification  // resize(index) function pointer
  },
  {
    "kinematics_pose_with_covariance",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__PredictedObject, kinematics_pose_with_covariance),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "kinematics_twist_with_covariance",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__PredictedObject, kinematics_twist_with_covariance),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "kinematics_predicted_paths",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__PredictedObject, kinematics_predicted_paths),  // bytes offset in struct
    NULL,  // default value
    PredictedObject__rosidl_typesupport_introspection_c__size_function__PredictedPath__kinematics_predicted_paths,  // size() function pointer
    PredictedObject__rosidl_typesupport_introspection_c__get_const_function__PredictedPath__kinematics_predicted_paths,  // get_const(index) function pointer
    PredictedObject__rosidl_typesupport_introspection_c__get_function__PredictedPath__kinematics_predicted_paths,  // get(index) function pointer
    PredictedObject__rosidl_typesupport_introspection_c__resize_function__PredictedPath__kinematics_predicted_paths  // resize(index) function pointer
  },
  {
    "shape",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(lidar_cluster_detection__msg__PredictedObject, shape),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_members = {
  "lidar_cluster_detection__msg",  // message namespace
  "PredictedObject",  // message name
  7,  // number of fields
  sizeof(lidar_cluster_detection__msg__PredictedObject),
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array,  // message members
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_init_function,  // function to initialize message memory (memory has to be allocated)
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_type_support_handle = {
  0,
  &PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_lidar_cluster_detection
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, PredictedObject)() {
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, unique_identifier_msgs, msg, UUID)();
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, ObjectClassification)();
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, PoseWithCovariance)();
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, TwistWithCovariance)();
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[5].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, PredictedPath)();
  PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_member_array[6].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, lidar_cluster_detection, msg, Shape)();
  if (!PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_type_support_handle.typesupport_identifier) {
    PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &PredictedObject__rosidl_typesupport_introspection_c__PredictedObject_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
