// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__FUNCTIONS_H_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "lidar_cluster_detection/msg/rosidl_generator_c__visibility_control.h"

#include "lidar_cluster_detection/msg/detail/detected_object_with_feature__struct.h"

/// Initialize msg/DetectedObjectWithFeature message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * lidar_cluster_detection__msg__DetectedObjectWithFeature
 * )) before or use
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__init(lidar_cluster_detection__msg__DetectedObjectWithFeature * msg);

/// Finalize msg/DetectedObjectWithFeature message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
void
lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(lidar_cluster_detection__msg__DetectedObjectWithFeature * msg);

/// Create msg/DetectedObjectWithFeature message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
lidar_cluster_detection__msg__DetectedObjectWithFeature *
lidar_cluster_detection__msg__DetectedObjectWithFeature__create();

/// Destroy msg/DetectedObjectWithFeature message.
/**
 * It calls
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
void
lidar_cluster_detection__msg__DetectedObjectWithFeature__destroy(lidar_cluster_detection__msg__DetectedObjectWithFeature * msg);

/// Check for msg/DetectedObjectWithFeature message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__are_equal(const lidar_cluster_detection__msg__DetectedObjectWithFeature * lhs, const lidar_cluster_detection__msg__DetectedObjectWithFeature * rhs);

/// Copy a msg/DetectedObjectWithFeature message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__copy(
  const lidar_cluster_detection__msg__DetectedObjectWithFeature * input,
  lidar_cluster_detection__msg__DetectedObjectWithFeature * output);

/// Initialize array of msg/DetectedObjectWithFeature messages.
/**
 * It allocates the memory for the number of elements and calls
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__init(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array, size_t size);

/// Finalize array of msg/DetectedObjectWithFeature messages.
/**
 * It calls
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
void
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__fini(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array);

/// Create array of msg/DetectedObjectWithFeature messages.
/**
 * It allocates the memory for the array and calls
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence *
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__create(size_t size);

/// Destroy array of msg/DetectedObjectWithFeature messages.
/**
 * It calls
 * lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
void
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__destroy(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array);

/// Check for msg/DetectedObjectWithFeature message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__are_equal(const lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * lhs, const lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * rhs);

/// Copy an array of msg/DetectedObjectWithFeature messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_lidar_cluster_detection
bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__copy(
  const lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * input,
  lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__FUNCTIONS_H_
