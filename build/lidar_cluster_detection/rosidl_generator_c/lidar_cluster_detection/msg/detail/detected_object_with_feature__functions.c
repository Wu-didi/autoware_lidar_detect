// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice
#include "lidar_cluster_detection/msg/detail/detected_object_with_feature__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>


// Include directives for member types
// Member `object`
#include "lidar_cluster_detection/msg/detail/detected_object__functions.h"
// Member `feature`
#include "sensor_msgs/msg/detail/point_cloud2__functions.h"

bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__init(lidar_cluster_detection__msg__DetectedObjectWithFeature * msg)
{
  if (!msg) {
    return false;
  }
  // object
  if (!lidar_cluster_detection__msg__DetectedObject__init(&msg->object)) {
    lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(msg);
    return false;
  }
  // feature
  if (!sensor_msgs__msg__PointCloud2__init(&msg->feature)) {
    lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(msg);
    return false;
  }
  return true;
}

void
lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(lidar_cluster_detection__msg__DetectedObjectWithFeature * msg)
{
  if (!msg) {
    return;
  }
  // object
  lidar_cluster_detection__msg__DetectedObject__fini(&msg->object);
  // feature
  sensor_msgs__msg__PointCloud2__fini(&msg->feature);
}

bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__are_equal(const lidar_cluster_detection__msg__DetectedObjectWithFeature * lhs, const lidar_cluster_detection__msg__DetectedObjectWithFeature * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // object
  if (!lidar_cluster_detection__msg__DetectedObject__are_equal(
      &(lhs->object), &(rhs->object)))
  {
    return false;
  }
  // feature
  if (!sensor_msgs__msg__PointCloud2__are_equal(
      &(lhs->feature), &(rhs->feature)))
  {
    return false;
  }
  return true;
}

bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__copy(
  const lidar_cluster_detection__msg__DetectedObjectWithFeature * input,
  lidar_cluster_detection__msg__DetectedObjectWithFeature * output)
{
  if (!input || !output) {
    return false;
  }
  // object
  if (!lidar_cluster_detection__msg__DetectedObject__copy(
      &(input->object), &(output->object)))
  {
    return false;
  }
  // feature
  if (!sensor_msgs__msg__PointCloud2__copy(
      &(input->feature), &(output->feature)))
  {
    return false;
  }
  return true;
}

lidar_cluster_detection__msg__DetectedObjectWithFeature *
lidar_cluster_detection__msg__DetectedObjectWithFeature__create()
{
  lidar_cluster_detection__msg__DetectedObjectWithFeature * msg = (lidar_cluster_detection__msg__DetectedObjectWithFeature *)malloc(sizeof(lidar_cluster_detection__msg__DetectedObjectWithFeature));
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(lidar_cluster_detection__msg__DetectedObjectWithFeature));
  bool success = lidar_cluster_detection__msg__DetectedObjectWithFeature__init(msg);
  if (!success) {
    free(msg);
    return NULL;
  }
  return msg;
}

void
lidar_cluster_detection__msg__DetectedObjectWithFeature__destroy(lidar_cluster_detection__msg__DetectedObjectWithFeature * msg)
{
  if (msg) {
    lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(msg);
  }
  free(msg);
}


bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__init(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  lidar_cluster_detection__msg__DetectedObjectWithFeature * data = NULL;
  if (size) {
    data = (lidar_cluster_detection__msg__DetectedObjectWithFeature *)calloc(size, sizeof(lidar_cluster_detection__msg__DetectedObjectWithFeature));
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = lidar_cluster_detection__msg__DetectedObjectWithFeature__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(&data[i - 1]);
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
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__fini(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array)
{
  if (!array) {
    return;
  }
  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(&array->data[i]);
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

lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence *
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__create(size_t size)
{
  lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array = (lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence *)malloc(sizeof(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence));
  if (!array) {
    return NULL;
  }
  bool success = lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__init(array, size);
  if (!success) {
    free(array);
    return NULL;
  }
  return array;
}

void
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__destroy(lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * array)
{
  if (array) {
    lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__fini(array);
  }
  free(array);
}

bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__are_equal(const lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * lhs, const lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!lidar_cluster_detection__msg__DetectedObjectWithFeature__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence__copy(
  const lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * input,
  lidar_cluster_detection__msg__DetectedObjectWithFeature__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(lidar_cluster_detection__msg__DetectedObjectWithFeature);
    lidar_cluster_detection__msg__DetectedObjectWithFeature * data =
      (lidar_cluster_detection__msg__DetectedObjectWithFeature *)realloc(output->data, allocation_size);
    if (!data) {
      return false;
    }
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!lidar_cluster_detection__msg__DetectedObjectWithFeature__init(&data[i])) {
        /* free currently allocated and return false */
        for (; i-- > output->capacity; ) {
          lidar_cluster_detection__msg__DetectedObjectWithFeature__fini(&data[i]);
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
    if (!lidar_cluster_detection__msg__DetectedObjectWithFeature__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
