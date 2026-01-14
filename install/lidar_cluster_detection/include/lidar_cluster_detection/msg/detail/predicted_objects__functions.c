// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from lidar_cluster_detection:msg/PredictedObjects.idl
// generated code does not contain a copyright notice
#include "lidar_cluster_detection/msg/detail/predicted_objects__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `objects`
#include "lidar_cluster_detection/msg/detail/predicted_object__functions.h"

bool
lidar_cluster_detection__msg__PredictedObjects__init(lidar_cluster_detection__msg__PredictedObjects * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    lidar_cluster_detection__msg__PredictedObjects__fini(msg);
    return false;
  }
  // objects
  if (!lidar_cluster_detection__msg__PredictedObject__Sequence__init(&msg->objects, 0)) {
    lidar_cluster_detection__msg__PredictedObjects__fini(msg);
    return false;
  }
  return true;
}

void
lidar_cluster_detection__msg__PredictedObjects__fini(lidar_cluster_detection__msg__PredictedObjects * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // objects
  lidar_cluster_detection__msg__PredictedObject__Sequence__fini(&msg->objects);
}

bool
lidar_cluster_detection__msg__PredictedObjects__are_equal(const lidar_cluster_detection__msg__PredictedObjects * lhs, const lidar_cluster_detection__msg__PredictedObjects * rhs)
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
  // objects
  if (!lidar_cluster_detection__msg__PredictedObject__Sequence__are_equal(
      &(lhs->objects), &(rhs->objects)))
  {
    return false;
  }
  return true;
}

bool
lidar_cluster_detection__msg__PredictedObjects__copy(
  const lidar_cluster_detection__msg__PredictedObjects * input,
  lidar_cluster_detection__msg__PredictedObjects * output)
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
  // objects
  if (!lidar_cluster_detection__msg__PredictedObject__Sequence__copy(
      &(input->objects), &(output->objects)))
  {
    return false;
  }
  return true;
}

lidar_cluster_detection__msg__PredictedObjects *
lidar_cluster_detection__msg__PredictedObjects__create()
{
  lidar_cluster_detection__msg__PredictedObjects * msg = (lidar_cluster_detection__msg__PredictedObjects *)malloc(sizeof(lidar_cluster_detection__msg__PredictedObjects));
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(lidar_cluster_detection__msg__PredictedObjects));
  bool success = lidar_cluster_detection__msg__PredictedObjects__init(msg);
  if (!success) {
    free(msg);
    return NULL;
  }
  return msg;
}

void
lidar_cluster_detection__msg__PredictedObjects__destroy(lidar_cluster_detection__msg__PredictedObjects * msg)
{
  if (msg) {
    lidar_cluster_detection__msg__PredictedObjects__fini(msg);
  }
  free(msg);
}


bool
lidar_cluster_detection__msg__PredictedObjects__Sequence__init(lidar_cluster_detection__msg__PredictedObjects__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  lidar_cluster_detection__msg__PredictedObjects * data = NULL;
  if (size) {
    data = (lidar_cluster_detection__msg__PredictedObjects *)calloc(size, sizeof(lidar_cluster_detection__msg__PredictedObjects));
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = lidar_cluster_detection__msg__PredictedObjects__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        lidar_cluster_detection__msg__PredictedObjects__fini(&data[i - 1]);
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
lidar_cluster_detection__msg__PredictedObjects__Sequence__fini(lidar_cluster_detection__msg__PredictedObjects__Sequence * array)
{
  if (!array) {
    return;
  }
  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      lidar_cluster_detection__msg__PredictedObjects__fini(&array->data[i]);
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

lidar_cluster_detection__msg__PredictedObjects__Sequence *
lidar_cluster_detection__msg__PredictedObjects__Sequence__create(size_t size)
{
  lidar_cluster_detection__msg__PredictedObjects__Sequence * array = (lidar_cluster_detection__msg__PredictedObjects__Sequence *)malloc(sizeof(lidar_cluster_detection__msg__PredictedObjects__Sequence));
  if (!array) {
    return NULL;
  }
  bool success = lidar_cluster_detection__msg__PredictedObjects__Sequence__init(array, size);
  if (!success) {
    free(array);
    return NULL;
  }
  return array;
}

void
lidar_cluster_detection__msg__PredictedObjects__Sequence__destroy(lidar_cluster_detection__msg__PredictedObjects__Sequence * array)
{
  if (array) {
    lidar_cluster_detection__msg__PredictedObjects__Sequence__fini(array);
  }
  free(array);
}

bool
lidar_cluster_detection__msg__PredictedObjects__Sequence__are_equal(const lidar_cluster_detection__msg__PredictedObjects__Sequence * lhs, const lidar_cluster_detection__msg__PredictedObjects__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!lidar_cluster_detection__msg__PredictedObjects__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
lidar_cluster_detection__msg__PredictedObjects__Sequence__copy(
  const lidar_cluster_detection__msg__PredictedObjects__Sequence * input,
  lidar_cluster_detection__msg__PredictedObjects__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(lidar_cluster_detection__msg__PredictedObjects);
    lidar_cluster_detection__msg__PredictedObjects * data =
      (lidar_cluster_detection__msg__PredictedObjects *)realloc(output->data, allocation_size);
    if (!data) {
      return false;
    }
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!lidar_cluster_detection__msg__PredictedObjects__init(&data[i])) {
        /* free currently allocated and return false */
        for (; i-- > output->capacity; ) {
          lidar_cluster_detection__msg__PredictedObjects__fini(&data[i]);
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
    if (!lidar_cluster_detection__msg__PredictedObjects__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
