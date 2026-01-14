// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from lidar_cluster_detection:msg/DetectedObject.idl
// generated code does not contain a copyright notice
#include "lidar_cluster_detection/msg/detail/detected_object__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `kinematics_pose_with_covariance`
#include "geometry_msgs/msg/detail/pose_with_covariance__functions.h"
// Member `shape`
#include "lidar_cluster_detection/msg/detail/shape__functions.h"
// Member `classification`
#include "lidar_cluster_detection/msg/detail/object_classification__functions.h"

bool
lidar_cluster_detection__msg__DetectedObject__init(lidar_cluster_detection__msg__DetectedObject * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    lidar_cluster_detection__msg__DetectedObject__fini(msg);
    return false;
  }
  // kinematics_pose_with_covariance
  if (!geometry_msgs__msg__PoseWithCovariance__init(&msg->kinematics_pose_with_covariance)) {
    lidar_cluster_detection__msg__DetectedObject__fini(msg);
    return false;
  }
  // shape
  if (!lidar_cluster_detection__msg__Shape__init(&msg->shape)) {
    lidar_cluster_detection__msg__DetectedObject__fini(msg);
    return false;
  }
  // classification
  if (!lidar_cluster_detection__msg__ObjectClassification__Sequence__init(&msg->classification, 0)) {
    lidar_cluster_detection__msg__DetectedObject__fini(msg);
    return false;
  }
  // existence_probability
  return true;
}

void
lidar_cluster_detection__msg__DetectedObject__fini(lidar_cluster_detection__msg__DetectedObject * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // kinematics_pose_with_covariance
  geometry_msgs__msg__PoseWithCovariance__fini(&msg->kinematics_pose_with_covariance);
  // shape
  lidar_cluster_detection__msg__Shape__fini(&msg->shape);
  // classification
  lidar_cluster_detection__msg__ObjectClassification__Sequence__fini(&msg->classification);
  // existence_probability
}

bool
lidar_cluster_detection__msg__DetectedObject__are_equal(const lidar_cluster_detection__msg__DetectedObject * lhs, const lidar_cluster_detection__msg__DetectedObject * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // kinematics_pose_with_covariance
  if (!geometry_msgs__msg__PoseWithCovariance__are_equal(
      &(lhs->kinematics_pose_with_covariance), &(rhs->kinematics_pose_with_covariance)))
  {
    return false;
  }
  // shape
  if (!lidar_cluster_detection__msg__Shape__are_equal(
      &(lhs->shape), &(rhs->shape)))
  {
    return false;
  }
  // classification
  if (!lidar_cluster_detection__msg__ObjectClassification__Sequence__are_equal(
      &(lhs->classification), &(rhs->classification)))
  {
    return false;
  }
  // existence_probability
  if (lhs->existence_probability != rhs->existence_probability) {
    return false;
  }
  return true;
}

bool
lidar_cluster_detection__msg__DetectedObject__copy(
  const lidar_cluster_detection__msg__DetectedObject * input,
  lidar_cluster_detection__msg__DetectedObject * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // kinematics_pose_with_covariance
  if (!geometry_msgs__msg__PoseWithCovariance__copy(
      &(input->kinematics_pose_with_covariance), &(output->kinematics_pose_with_covariance)))
  {
    return false;
  }
  // shape
  if (!lidar_cluster_detection__msg__Shape__copy(
      &(input->shape), &(output->shape)))
  {
    return false;
  }
  // classification
  if (!lidar_cluster_detection__msg__ObjectClassification__Sequence__copy(
      &(input->classification), &(output->classification)))
  {
    return false;
  }
  // existence_probability
  output->existence_probability = input->existence_probability;
  return true;
}

lidar_cluster_detection__msg__DetectedObject *
lidar_cluster_detection__msg__DetectedObject__create()
{
  lidar_cluster_detection__msg__DetectedObject * msg = (lidar_cluster_detection__msg__DetectedObject *)malloc(sizeof(lidar_cluster_detection__msg__DetectedObject));
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(lidar_cluster_detection__msg__DetectedObject));
  bool success = lidar_cluster_detection__msg__DetectedObject__init(msg);
  if (!success) {
    free(msg);
    return NULL;
  }
  return msg;
}

void
lidar_cluster_detection__msg__DetectedObject__destroy(lidar_cluster_detection__msg__DetectedObject * msg)
{
  if (msg) {
    lidar_cluster_detection__msg__DetectedObject__fini(msg);
  }
  free(msg);
}


bool
lidar_cluster_detection__msg__DetectedObject__Sequence__init(lidar_cluster_detection__msg__DetectedObject__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  lidar_cluster_detection__msg__DetectedObject * data = NULL;
  if (size) {
    data = (lidar_cluster_detection__msg__DetectedObject *)calloc(size, sizeof(lidar_cluster_detection__msg__DetectedObject));
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = lidar_cluster_detection__msg__DetectedObject__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        lidar_cluster_detection__msg__DetectedObject__fini(&data[i - 1]);
      }
      free(data);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
lidar_cluster_detection__msg__DetectedObject__Sequence__fini(lidar_cluster_detection__msg__DetectedObject__Sequence * array)
{
  if (!array) {
    return;
  }
  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      lidar_cluster_detection__msg__DetectedObject__fini(&array->data[i]);
    }
    free(array->data);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

lidar_cluster_detection__msg__DetectedObject__Sequence *
lidar_cluster_detection__msg__DetectedObject__Sequence__create(size_t size)
{
  lidar_cluster_detection__msg__DetectedObject__Sequence * array = (lidar_cluster_detection__msg__DetectedObject__Sequence *)malloc(sizeof(lidar_cluster_detection__msg__DetectedObject__Sequence));
  if (!array) {
    return NULL;
  }
  bool success = lidar_cluster_detection__msg__DetectedObject__Sequence__init(array, size);
  if (!success) {
    free(array);
    return NULL;
  }
  return array;
}

void
lidar_cluster_detection__msg__DetectedObject__Sequence__destroy(lidar_cluster_detection__msg__DetectedObject__Sequence * array)
{
  if (array) {
    lidar_cluster_detection__msg__DetectedObject__Sequence__fini(array);
  }
  free(array);
}

bool
lidar_cluster_detection__msg__DetectedObject__Sequence__are_equal(const lidar_cluster_detection__msg__DetectedObject__Sequence * lhs, const lidar_cluster_detection__msg__DetectedObject__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!lidar_cluster_detection__msg__DetectedObject__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
lidar_cluster_detection__msg__DetectedObject__Sequence__copy(
  const lidar_cluster_detection__msg__DetectedObject__Sequence * input,
  lidar_cluster_detection__msg__DetectedObject__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(lidar_cluster_detection__msg__DetectedObject);
    lidar_cluster_detection__msg__DetectedObject * data =
      (lidar_cluster_detection__msg__DetectedObject *)realloc(output->data, allocation_size);
    if (!data) {
      return false;
    }
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!lidar_cluster_detection__msg__DetectedObject__init(&data[i])) {
        /* free currently allocated and return false */
        for (; i-- > output->capacity; ) {
          lidar_cluster_detection__msg__DetectedObject__fini(&data[i]);
        }
        free(data);
        return false;
      }
    }
    output->data = data;
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!lidar_cluster_detection__msg__DetectedObject__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
