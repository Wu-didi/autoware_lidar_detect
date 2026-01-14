// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__STRUCT_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__STRUCT_HPP_

#include <rosidl_runtime_cpp/bounded_vector.hpp>
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>


// Include directives for member types
// Member 'object'
#include "lidar_cluster_detection/msg/detail/detected_object__struct.hpp"
// Member 'feature'
#include "sensor_msgs/msg/detail/point_cloud2__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__lidar_cluster_detection__msg__DetectedObjectWithFeature __attribute__((deprecated))
#else
# define DEPRECATED__lidar_cluster_detection__msg__DetectedObjectWithFeature __declspec(deprecated)
#endif

namespace lidar_cluster_detection
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DetectedObjectWithFeature_
{
  using Type = DetectedObjectWithFeature_<ContainerAllocator>;

  explicit DetectedObjectWithFeature_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object(_init),
    feature(_init)
  {
    (void)_init;
  }

  explicit DetectedObjectWithFeature_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : object(_alloc, _init),
    feature(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _object_type =
    lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>;
  _object_type object;
  using _feature_type =
    sensor_msgs::msg::PointCloud2_<ContainerAllocator>;
  _feature_type feature;

  // setters for named parameter idiom
  Type & set__object(
    const lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> & _arg)
  {
    this->object = _arg;
    return *this;
  }
  Type & set__feature(
    const sensor_msgs::msg::PointCloud2_<ContainerAllocator> & _arg)
  {
    this->feature = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator> *;
  using ConstRawPtr =
    const lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__lidar_cluster_detection__msg__DetectedObjectWithFeature
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__lidar_cluster_detection__msg__DetectedObjectWithFeature
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObjectWithFeature_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DetectedObjectWithFeature_ & other) const
  {
    if (this->object != other.object) {
      return false;
    }
    if (this->feature != other.feature) {
      return false;
    }
    return true;
  }
  bool operator!=(const DetectedObjectWithFeature_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DetectedObjectWithFeature_

// alias to use template instance with default allocator
using DetectedObjectWithFeature =
  lidar_cluster_detection::msg::DetectedObjectWithFeature_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__STRUCT_HPP_
