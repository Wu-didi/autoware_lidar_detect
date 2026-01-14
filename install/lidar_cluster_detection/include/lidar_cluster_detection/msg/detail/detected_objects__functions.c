// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from lidar_cluster_detection:msg/DetectedObjects.idl
// generated code does not contain a copyright notice
#include "lidar_cluster_detection/msg/detail/detected_objects__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `objects`
#include "lidar_cluster_detection/msg/detail/detected_object__functions.h"

bool
lidar_cluster_detection__msg__DetectedObjects__init(lidar_cluster_detection__msg__DetectedObjects * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    lidar_cluster_detection__msg__DetectedObjects__fini(msg);
    return false;
  }
  // objects
  if (!lidar_cluster_detection__msg__DetectedObject__Sequence__init(&msg->objects, 0)) {
    lidar_cluster_detection__msg__DetectedObjects__fini(msg);
    return false;
  }
  return true;
}

void
lidar_cluster_detection__msg__DetectedObjects__fini(lidar_cluster_detection__msg__DetectedObjects * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // objects
  lidar_cluster_detection__msg__DetectedObject__Sequence__fini(&msg->objects);
}

bool
lidar_cluster_detection__msg__DetectedObjects__are_equal(const lidar_cluster_detection__msg__DetectedObjects * lhs, const lidar_cluster_detection__msg__DetectedObjects * rhs)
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
  if (!lidar_cluster_detection__msg__DetectedObject__Sequence__are_equal(
      &(lhs->objects), &(rhs->objects)))
  {
    return false;
  }
  return true;
}

bool
lidar_cluster_detection__msg__DetectedObjects__copy(
  const lidar_cluster_detection__msg__DetectedObjects * input,
  lidar_cluster_detection__msg__DetectedObjects * output)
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
  if (!lidar_cluster_detection__msg__DetectedObject__Sequence__copy(
      &(input->objects), &(output->objects)))
  {
    return false;
  }
  return true;
}

lidar_cluster_detection__msg__DetectedObjects *
lidar_cluster_detection__msg__DetectedObjects__create()
{
  lidar_cluster_detection__msg__DetectedObjects * msg = (lidar_cluster_detection__msg__DetectedObjects *)malloc(sizeof(lidar_cluster_detection__msg__DetectedObjects));
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(lidar_cluster_detection__msg__DetectedObjects));
  bool success = lidar_cluster_detection__msg__DetectedObjects__init(msg);
  if (!success) {
    free(msg);
    return NULL;
  }
  return msg;
}

void
lidar_cluster_detection__msg__DetectedObjects__destroy(lidar_cluster_detection__msg__DetectedObjects * msg)
{
  if (msg) {
    lidar_cluster_detection__msg__DetectedObjects__fini(msg);
  }
  free(msg);
}


bool
lidar_cluster_detection__msg__DetectedObjects__Sequence__init(lidar_cluster_detection__msg__DetectedObjects__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  lidar_cluster_detection__msg__DetectedObjects * data = NULL;
  if (size) {
    data = (lidar_cluster_detection__msg__DetectedObjects *)calloc(size, sizeof(lidar_cluster_detection__msg__DetectedObjects));
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = lidar_cluster_detection__msg__DetectedObjects__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        lidar_cluster_detection__msg__DetectedObjects__fini(&data[i - 1]);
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
lidar_cluster_detection__msg__DetectedObjects__Sequence__fini(lidar_cluster_detection__msg__DetectedObjects__Sequence * array)
{
  if (!array) {
    return;
  }
  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      lidar_cluster_detection__msg__DetectedObjects__fini(&array->data[i]);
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

lidar_cluster_detection__msg__DetectedObjects__Sequence *
lidar_cluster_detection__msg__DetectedObjects__Sequence__create(size_t size)
{
  lidar_cluster_detection__msg__DetectedObjects__Sequence * array = (lidar_cluster_detection__msg__DetectedObjects__Sequence *)malloc(sizeof(lidar_cluster_detection__msg__DetectedObjects__Sequence));
  if (!array) {
    return NULL;
  }
  bool success = lidar_cluster_detection__msg__DetectedObjects__Sequence__init(array, size);
  if (!success) {
    free(array);
    return NULL;
  }
  return array;
}

void
lidar_cluster_detection__msg__DetectedObjects__Sequence__destroy(lidar_cluster_detection__msg__DetectedObjects__Sequence * array)
{
  if (array) {
    lidar_cluster_detection__msg__DetectedObjects__Sequence__fini(array);
  }
  free(array);
}

bool
lidar_cluster_detection__msg__DetectedObjects__Sequence__are_equal(const lidar_cluster_detection__msg__DetectedObjects__Sequence * lhs, const lidar_cluster_detection__msg__DetectedObjects__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!lidar_cluster_detection__msg__DetectedObjects__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
lidar_cluster_detection__msg__DetectedObjects__Sequence__copy(
  const lidar_cluster_detection__msg__DetectedObjects__Sequence * input,
  lidar_cluster_detection__msg__DetectedObjects__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(lidar_cluster_detection__msg__DetectedObjects);
    lidar_cluster_detection__msg__DetectedObjects * data =
      (lidar_cluster_detection__msg__DetectedObjects *)realloc(output->data, allocation_size);
    if (!data) {
      return false;
    }
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!lidar_cluster_detection__msg__DetectedObjects__init(&data[i])) {
        /* free currently allocated and return false */
        for (; i-- > output->capacity; ) {
          lidar_cluster_detection__msg__DetectedObjects__fini(&data[i]);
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
    if (!lidar_cluster_detection__msg__DetectedObjects__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
