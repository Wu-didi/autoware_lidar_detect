// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/TrackedObject.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECT__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'object_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'classification'
#include "lidar_cluster_detection/msg/detail/object_classification__struct.h"
// Member 'kinematics_pose_with_covariance'
#include "geometry_msgs/msg/detail/pose_with_covariance__struct.h"
// Member 'kinematics_twist_with_covariance'
#include "geometry_msgs/msg/detail/twist_with_covariance__struct.h"
// Member 'shape'
#include "lidar_cluster_detection/msg/detail/shape__struct.h"

// Struct defined in msg/TrackedObject in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__TrackedObject
{
  unique_identifier_msgs__msg__UUID object_id;
  float existence_probability;
  lidar_cluster_detection__msg__ObjectClassification__Sequence classification;
  geometry_msgs__msg__PoseWithCovariance kinematics_pose_with_covariance;
  geometry_msgs__msg__TwistWithCovariance kinematics_twist_with_covariance;
  lidar_cluster_detection__msg__Shape shape;
} lidar_cluster_detection__msg__TrackedObject;

// Struct for a sequence of lidar_cluster_detection__msg__TrackedObject.
typedef struct lidar_cluster_detection__msg__TrackedObject__Sequence
{
  lidar_cluster_detection__msg__TrackedObject * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__TrackedObject__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECT__STRUCT_H_
