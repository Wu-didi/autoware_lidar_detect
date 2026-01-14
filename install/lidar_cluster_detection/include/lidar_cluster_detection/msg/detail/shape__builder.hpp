// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/Shape.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__SHAPE__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__SHAPE__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/shape__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_Shape_footprint
{
public:
  explicit Init_Shape_footprint(::lidar_cluster_detection::msg::Shape & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::Shape footprint(::lidar_cluster_detection::msg::Shape::_footprint_type arg)
  {
    msg_.footprint = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::Shape msg_;
};

class Init_Shape_dimensions
{
public:
  explicit Init_Shape_dimensions(::lidar_cluster_detection::msg::Shape & msg)
  : msg_(msg)
  {}
  Init_Shape_footprint dimensions(::lidar_cluster_detection::msg::Shape::_dimensions_type arg)
  {
    msg_.dimensions = std::move(arg);
    return Init_Shape_footprint(msg_);
  }

private:
  ::lidar_cluster_detection::msg::Shape msg_;
};

class Init_Shape_type
{
public:
  Init_Shape_type()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Shape_dimensions type(::lidar_cluster_detection::msg::Shape::_type_type arg)
  {
    msg_.type = std::move(arg);
    return Init_Shape_dimensions(msg_);
  }

private:
  ::lidar_cluster_detection::msg::Shape msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::Shape>()
{
  return lidar_cluster_detection::msg::builder::Init_Shape_type();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__SHAPE__BUILDER_HPP_
