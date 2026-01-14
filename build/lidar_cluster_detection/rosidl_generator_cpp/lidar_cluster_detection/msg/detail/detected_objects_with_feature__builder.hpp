// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObjectsWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS_WITH_FEATURE__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS_WITH_FEATURE__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/detected_objects_with_feature__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_DetectedObjectsWithFeature_feature_objects
{
public:
  explicit Init_DetectedObjectsWithFeature_feature_objects(::lidar_cluster_detection::msg::DetectedObjectsWithFeature & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::DetectedObjectsWithFeature feature_objects(::lidar_cluster_detection::msg::DetectedObjectsWithFeature::_feature_objects_type arg)
  {
    msg_.feature_objects = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObjectsWithFeature msg_;
};

class Init_DetectedObjectsWithFeature_header
{
public:
  Init_DetectedObjectsWithFeature_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DetectedObjectsWithFeature_feature_objects header(::lidar_cluster_detection::msg::DetectedObjectsWithFeature::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DetectedObjectsWithFeature_feature_objects(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObjectsWithFeature msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::DetectedObjectsWithFeature>()
{
  return lidar_cluster_detection::msg::builder::Init_DetectedObjectsWithFeature_header();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECTS_WITH_FEATURE__BUILDER_HPP_
