// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObject.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/detected_object__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_DetectedObject_existence_probability
{
public:
  explicit Init_DetectedObject_existence_probability(::lidar_cluster_detection::msg::DetectedObject & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::DetectedObject existence_probability(::lidar_cluster_detection::msg::DetectedObject::_existence_probability_type arg)
  {
    msg_.existence_probability = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObject msg_;
};

class Init_DetectedObject_classification
{
public:
  explicit Init_DetectedObject_classification(::lidar_cluster_detection::msg::DetectedObject & msg)
  : msg_(msg)
  {}
  Init_DetectedObject_existence_probability classification(::lidar_cluster_detection::msg::DetectedObject::_classification_type arg)
  {
    msg_.classification = std::move(arg);
    return Init_DetectedObject_existence_probability(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObject msg_;
};

class Init_DetectedObject_shape
{
public:
  explicit Init_DetectedObject_shape(::lidar_cluster_detection::msg::DetectedObject & msg)
  : msg_(msg)
  {}
  Init_DetectedObject_classification shape(::lidar_cluster_detection::msg::DetectedObject::_shape_type arg)
  {
    msg_.shape = std::move(arg);
    return Init_DetectedObject_classification(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObject msg_;
};

class Init_DetectedObject_kinematics_pose_with_covariance
{
public:
  explicit Init_DetectedObject_kinematics_pose_with_covariance(::lidar_cluster_detection::msg::DetectedObject & msg)
  : msg_(msg)
  {}
  Init_DetectedObject_shape kinematics_pose_with_covariance(::lidar_cluster_detection::msg::DetectedObject::_kinematics_pose_with_covariance_type arg)
  {
    msg_.kinematics_pose_with_covariance = std::move(arg);
    return Init_DetectedObject_shape(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObject msg_;
};

class Init_DetectedObject_header
{
public:
  Init_DetectedObject_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DetectedObject_kinematics_pose_with_covariance header(::lidar_cluster_detection::msg::DetectedObject::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DetectedObject_kinematics_pose_with_covariance(msg_);
  }

private:
  ::lidar_cluster_detection::msg::DetectedObject msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::DetectedObject>()
{
  return lidar_cluster_detection::msg::builder::Init_DetectedObject_header();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT__BUILDER_HPP_
