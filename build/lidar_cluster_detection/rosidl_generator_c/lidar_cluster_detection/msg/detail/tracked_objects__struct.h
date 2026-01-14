// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/TrackedObjects.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECTS__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECTS__STRUCT_H_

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
// Member 'objects'
#include "lidar_cluster_detection/msg/detail/tracked_object__struct.h"

// Struct defined in msg/TrackedObjects in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__TrackedObjects
{
  std_msgs__msg__Header header;
  lidar_cluster_detection__msg__TrackedObject__Sequence objects;
} lidar_cluster_detection__msg__TrackedObjects;

// Struct for a sequence of lidar_cluster_detection__msg__TrackedObjects.
typedef struct lidar_cluster_detection__msg__TrackedObjects__Sequence
{
  lidar_cluster_detection__msg__TrackedObjects * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__TrackedObjects__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECTS__STRUCT_H_
