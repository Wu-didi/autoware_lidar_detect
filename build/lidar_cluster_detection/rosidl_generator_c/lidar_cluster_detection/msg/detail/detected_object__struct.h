// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/DetectedObject.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'kinematics_pose_with_covariance'
#include "geometry_msgs/msg/detail/pose_with_covariance__struct.h"
// Member 'shape'
#include "lidar_cluster_detection/msg/detail/shape__struct.h"
// Member 'classification'
#include "lidar_cluster_detection/msg/detail/object_classification__struct.h"

// Struct defined in msg/DetectedObject in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__DetectedObject
{
  std_msgs__msg__Header header;
  geometry_msgs__msg__PoseWithCovariance kinematics_pose_with_covariance;
  lidar_cluster_detection__msg__Shape shape;
  lidar_cluster_detection__msg__ObjectClassification__Sequence classification;
  float existence_probability;
} lidar_cluster_detection__msg__DetectedObject;

// Struct for a sequence of lidar_cluster_detection__msg__DetectedObject.
typedef struct lidar_cluster_detection__msg__DetectedObject__Sequence
{
  lidar_cluster_detection__msg__DetectedObject * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__DetectedObject__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__STRUCT_H_
