// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/Shape.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__SHAPE__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__SHAPE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'BOUNDING_BOX'.
enum
{
  lidar_cluster_detection__msg__Shape__BOUNDING_BOX = 0
};

/// Constant 'CYLINDER'.
enum
{
  lidar_cluster_detection__msg__Shape__CYLINDER = 1
};

/// Constant 'POLYGON'.
enum
{
  lidar_cluster_detection__msg__Shape__POLYGON = 2
};

// Include directives for member types
// Member 'dimensions'
#include "geometry_msgs/msg/detail/vector3__struct.h"
// Member 'footprint'
#include "geometry_msgs/msg/detail/polygon__struct.h"

// Struct defined in msg/Shape in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__Shape
{
  uint8_t type;
  geometry_msgs__msg__Vector3 dimensions;
  geometry_msgs__msg__Polygon footprint;
} lidar_cluster_detection__msg__Shape;

// Struct for a sequence of lidar_cluster_detection__msg__Shape.
typedef struct lidar_cluster_detection__msg__Shape__Sequence
{
  lidar_cluster_detection__msg__Shape * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__Shape__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__SHAPE__STRUCT_H_
