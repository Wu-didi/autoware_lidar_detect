// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from lidar_cluster_detection:msg/ObjectClassification.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__STRUCT_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__STRUCT_HPP_

#include <rosidl_runtime_cpp/bounded_vector.hpp>
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>


#ifndef _WIN32
# define DEPRECATED__lidar_cluster_detection__msg__ObjectClassification __attribute__((deprecated))
#else
# define DEPRECATED__lidar_cluster_detection__msg__ObjectClassification __declspec(deprecated)
#endif

namespace lidar_cluster_detection
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ObjectClassification_
{
  using Type = ObjectClassification_<ContainerAllocator>;

  explicit ObjectClassification_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->label = 0;
      this->probability = 0.0f;
    }
  }

  explicit ObjectClassification_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->label = 0;
      this->probability = 0.0f;
    }
  }

  // field types and members
  using _label_type =
    uint8_t;
  _label_type label;
  using _probability_type =
    float;
  _probability_type probability;

  // setters for named parameter idiom
  Type & set__label(
    const uint8_t & _arg)
  {
    this->label = _arg;
    return *this;
  }
  Type & set__probability(
    const float & _arg)
  {
    this->probability = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t UNKNOWN =
    0u;
  static constexpr uint8_t CAR =
    1u;
  static constexpr uint8_t TRUCK =
    2u;
  static constexpr uint8_t BUS =
    3u;
  static constexpr uint8_t BICYCLE =
    4u;
  static constexpr uint8_t MOTORBIKE =
    5u;
  static constexpr uint8_t PEDESTRIAN =
    6u;

  // pointer types
  using RawPtr =
    lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator> *;
  using ConstRawPtr =
    const lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__lidar_cluster_detection__msg__ObjectClassification
    std::shared_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__lidar_cluster_detection__msg__ObjectClassification
    std::shared_ptr<lidar_cluster_detection::msg::ObjectClassification_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ObjectClassification_ & other) const
  {
    if (this->label != other.label) {
      return false;
    }
    if (this->probability != other.probability) {
      return false;
    }
    return true;
  }
  bool operator!=(const ObjectClassification_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ObjectClassification_

// alias to use template instance with default allocator
using ObjectClassification =
  lidar_cluster_detection::msg::ObjectClassification_<std::allocator<void>>;

// constant definitions
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::UNKNOWN;
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::CAR;
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::TRUCK;
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::BUS;
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::BICYCLE;
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::MOTORBIKE;
template<typename ContainerAllocator>
constexpr uint8_t ObjectClassification_<ContainerAllocator>::PEDESTRIAN;

}  // namespace msg

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__STRUCT_HPP_
