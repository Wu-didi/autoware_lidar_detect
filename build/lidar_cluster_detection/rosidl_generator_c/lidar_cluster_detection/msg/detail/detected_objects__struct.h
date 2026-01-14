// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/DetectedObjects.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS__STRUCT_H_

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
#include "lidar_cluster_detection/msg/detail/detected_object__struct.h"

// Struct defined in msg/DetectedObjects in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__DetectedObjects
{
  std_msgs__msg__Header header;
  lidar_cluster_detection__msg__DetectedObject__Sequence objects;
} lidar_cluster_detection__msg__DetectedObjects;

// Struct for a sequence of lidar_cluster_detection__msg__DetectedObjects.
typedef struct lidar_cluster_detection__msg__DetectedObjects__Sequence
{
  lidar_cluster_detection__msg__DetectedObjects * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__DetectedObjects__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS__STRUCT_H_
