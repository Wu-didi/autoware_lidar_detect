// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'object'
#include "lidar_cluster_detection/msg/detail/detected_object__struct.h"
// Member 'feature'
#include "sensor_msgs/msg/detail/point_cloud2__struct.h"

// Struct defined in msg/DetectedObjectWithFeature in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__DetectedObjectWithFeature
{
  lidar_cluster_detection__msg__DetectedObject object;
  sensor_msgs__msg__PointCloud2 feature;
} lidar_cluster_detection__msg__DetectedObjectWithFeature;

// Struct for a sequence of lidar_cluster_detection__msg__DetectedObjectWithFeature.
typedef struct lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence
{
  lidar_cluster_detection__msg__DetectedObjectWithFeature * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__STRUCT_H_
