// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObjects.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/detected_objects__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_DetectedObjects_objects
{
public:
  explicit Init_DetectedObjects_objects(::lidar_cluster_detection::msg::DetectedObjects & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::DetectedObjects objects(::lidar_cluster_detection::msg::DetectedObjects::_objects_type arg)
  {
    msg_.objects = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObjects msg_;
};

class Init_DetectedObjects_header
{
public:
  Init_DetectedObjects_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DetectedObjects_objects header(::lidar_cluster_detection::msg::DetectedObjects::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DetectedObjects_objects(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObjects msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::DetectedObjects>()
{
  return lidar_cluster_detection::msg::builder::Init_DetectedObjects_header();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS__BUILDER_HPP_
