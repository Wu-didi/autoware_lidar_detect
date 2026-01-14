// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from lidar_cluster_detection:msg/ObjectClassification.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__STRUCT_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'UNKNOWN'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__UNKNOWN = 0
};

/// Constant 'CAR'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__CAR = 1
};

/// Constant 'TRUCK'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__TRUCK = 2
};

/// Constant 'BUS'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__BUS = 3
};

/// Constant 'BICYCLE'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__BICYCLE = 4
};

/// Constant 'MOTORBIKE'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__MOTORBIKE = 5
};

/// Constant 'PEDESTRIAN'.
enum
{
  lidar_cluster_detection__msg__ObjectClassification__PEDESTRIAN = 6
};

// Struct defined in msg/ObjectClassification in the package lidar_cluster_detection.
typedef struct lidar_cluster_detection__msg__ObjectClassification
{
  uint8_t label;
  float probability;
} lidar_cluster_detection__msg__ObjectClassification;

// Struct for a sequence of lidar_cluster_detection__msg__ObjectClassification.
typedef struct lidar_cluster_detection__msg__ObjectClassification__Sequence
{
  lidar_cluster_detection__msg__ObjectClassification * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} lidar_cluster_detection__msg__ObjectClassification__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__STRUCT_H_
