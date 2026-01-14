// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/PredictedPath.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'path'
#include "geometry_msgs/msg/detail/pose__struct.h"
// Member 'time_step'
#include "builtin_interfaces/msg/detail/duration__struct.h"

// Struct defined in msg/PredictedPath in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__PredictedPath
{
  geometry_msgs__msg__Pose__Sequence path;
  float confidence;
  builtin_interfaces__msg__Duration time_step;
} lidar_cluster_detection__msg__PredictedPath;

// Struct for a sequence of lidar_cluster_detection__msg__PredictedPath.
typedef struct lidar_cluster_detection__msg__PredictedPath__Sequence
{
  lidar_cluster_detection__msg__PredictedPath * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__PredictedPath__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__STRUCT_H_
