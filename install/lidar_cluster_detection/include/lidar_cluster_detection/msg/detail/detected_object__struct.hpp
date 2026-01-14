// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObject.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__STRUCT_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__STRUCT_HPP_

#include <rosidl_runtime_cpp/bounded_vector.hpp>
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'kinematics_pose_with_covariance'
#include "geometry_msgs/msg/detail/pose_with_covariance__struct.hpp"
// Member 'shape'
#include "lidar_cluster_detection/msg/detail/shape__struct.hpp"
// Member 'classification'
#include "lidar_cluster_detection/msg/detail/object_classification__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__lidar_cluster_detection__msg__DetectedObject __attribute__((deprecated))
#else
# define DEPRECATED__lidar_cluster_detection__msg__DetectedObject __declspec(deprecated)
#endif

namespace lidar_cluster_detection
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DetectedObject_
{
  using Type = DetectedObject_<ContainerAllocator>;

  explicit DetectedObject_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    kinematics_pose_with_covariance(_init),
    shape(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->existence_probability = 0.0f;
    }
  }

  explicit DetectedObject_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    kinematics_pose_with_covariance(_alloc, _init),
    shape(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->existence_probability = 0.0f;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _kinematics_pose_with_covariance_type =
    geometry_msgs::msg::PoseWithCovariance_<ContainerAllocator>;
  _kinematics_pose_with_covariance_type kinematics_pose_with_covariance;
  using _shape_type =
    lidar_cluster_detection::msg::Shape_<ContainerAllocator>;
  _shape_type shape;
  using _classification_type =
    std::vector<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>>;
  _classification_type classification;
  using _existence_probability_type =
    float;
  _existence_probability_type existence_probability;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__kinematics_pose_with_covariance(
    const geometry_msgs::msg::PoseWithCovariance_<ContainerAllocator> & _arg)
  {
    this->kinematics_pose_with_covariance = _arg;
    return *this;
  }
  Type & set__shape(
    const lidar_cluster_detection::msg::Shape_<ContainerAllocator> & _arg)
  {
    this->shape = _arg;
    return *this;
  }
  Type & set__classification(
    const std::vector<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>> & _arg)
  {
    this->classification = _arg;
    return *this;
  }
  Type & set__existence_probability(
    const float & _arg)
  {
    this->existence_probability = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> *;
  using ConstRawPtr =
    const lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__lidar_cluster_detection__msg__DetectedObject
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__lidar_cluster_detection__msg__DetectedObject
    std::shared_ptr<lidar_cluster_detection::msg::DetectedObject_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DetectedObject_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->kinematics_pose_with_covariance != other.kinematics_pose_with_covariance) {
      return false;
    }
    if (this->shape != other.shape) {
      return false;
    }
    if (this->classification != other.classification) {
      return false;
    }
    if (this->existence_probability != other.existence_probability) {
      return false;
    }
    return true;
  }
  bool operator!=(const DetectedObject_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DetectedObject_

// alias to use template instance with default allocator
using DetectedObject =
  lidar_cluster_detection::msg::DetectedObject_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__STRUCT_HPP_
