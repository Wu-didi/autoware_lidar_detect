// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/TrackedObjects.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECTS__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECTS__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/tracked_objects__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_TrackedObjects_objects
{
public:
  explicit Init_TrackedObjects_objects(::lidar_cluster_detection::msg::TrackedObjects & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::TrackedObjects objects(::lidar_cluster_detection::msg::TrackedObjects::_objects_type arg)
  {
    msg_.objects = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::TrackedObjects msg_;
};

class Init_TrackedObjects_header
{
public:
  Init_TrackedObjects_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TrackedObjects_objects header(::lidar_cluster_detection::msg::TrackedObjects::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_TrackedObjects_objects(msg_);
  }

private:
  ::lidar_cluster_detection::msg::TrackedObjects msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::TrackedObjects>()
{
  return lidar_cluster_detection::msg::builder::Init_TrackedObjects_header();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECTS__BUILDER_HPP_
