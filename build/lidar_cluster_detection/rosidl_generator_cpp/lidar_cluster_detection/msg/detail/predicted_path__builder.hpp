// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/PredictedPath.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/predicted_path__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_PredictedPath_time_step
{
public:
  explicit Init_PredictedPath_time_step(::lidar_cluster_detection::msg::PredictedPath & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::PredictedPath time_step(::lidar_cluster_detection::msg::PredictedPath::_time_step_type arg)
  {
    msg_.time_step = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedPath msg_;
};

class Init_PredictedPath_confidence
{
public:
  explicit Init_PredictedPath_confidence(::lidar_cluster_detection::msg::PredictedPath & msg)
  : msg_(msg)
  {}
  Init_PredictedPath_time_step confidence(::lidar_cluster_detection::msg::PredictedPath::_confidence_type arg)
  {
    msg_.confidence = std::move(arg);
    return Init_PredictedPath_time_step(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedPath msg_;
};

class Init_PredictedPath_path
{
public:
  Init_PredictedPath_path()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PredictedPath_confidence path(::lidar_cluster_detection::msg::PredictedPath::_path_type arg)
  {
    msg_.path = std::move(arg);
    return Init_PredictedPath_confidence(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedPath msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::PredictedPath>()
{
  return lidar_cluster_detection::msg::builder::Init_PredictedPath_path();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__BUILDER_HPP_
