// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/detected_object_with_feature__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_DetectedObjectWithFeature_feature
{
public:
  explicit Init_DetectedObjectWithFeature_feature(::lidar_cluster_detection::msg::DetectedObjectWithFeature & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::DetectedObjectWithFeature feature(::lidar_cluster_detection::msg::DetectedObjectWithFeature::_feature_type arg)
  {
    msg_.feature = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObjectWithFeature msg_;
};

class Init_DetectedObjectWithFeature_object
{
public:
  Init_DetectedObjectWithFeature_object()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DetectedObjectWithFeature_feature object(::lidar_cluster_detection::msg::DetectedObjectWithFeature::_object_type arg)
  {
    msg_.object = std::move(arg);
    return Init_DetectedObjectWithFeature_feature(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObjectWithFeature msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::DetectedObjectWithFeature>()
{
  return lidar_cluster_detection::msg::builder::Init_DetectedObjectWithFeature_object();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__BUILDER_HPP_
