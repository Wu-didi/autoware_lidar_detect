// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/ObjectClassification.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/object_classification__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_ObjectClassification_probability
{
public:
  explicit Init_ObjectClassification_probability(::lidar_cluster_detection::msg::ObjectClassification & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::ObjectClassification probability(::lidar_cluster_detection::msg::ObjectClassification::_probability_type arg)
  {
    msg_.probability = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::ObjectClassification msg_;
};

class Init_ObjectClassification_label
{
public:
  Init_ObjectClassification_label()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ObjectClassification_probability label(::lidar_cluster_detection::msg::ObjectClassification::_label_type arg)
  {
    msg_.label = std::move(arg);
    return Init_ObjectClassification_probability(msg_);
  }

private:
  ::lidar_cluster_detection::msg::ObjectClassification msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::ObjectClassification>()
{
  return lidar_cluster_detection::msg::builder::Init_ObjectClassification_label();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__OBJECT_CLASSIFICATION__BUILDER_HPP_
