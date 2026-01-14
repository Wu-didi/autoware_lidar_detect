// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from lidar_cluster_detection:msg/PredictedObject.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_OBJECT__BUILDER_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_OBJECT__BUILDER_HPP_

#include "lidar_cluster_detection/msg/detail/predicted_object__struct.hpp"
#include <rosidl_runtime_cpp/message_initialization.hpp>
#include <algorithm>
#include <utility>


namespace lidar_cluster_detection
{

namespace msg
{

namespace builder
{

class Init_PredictedObject_shape
{
public:
  explicit Init_PredictedObject_shape(::lidar_cluster_detection::msg::PredictedObject & msg)
  : msg_(msg)
  {}
  ::lidar_cluster_detection::msg::PredictedObject shape(::lidar_cluster_detection::msg::PredictedObject::_shape_type arg)
  {
    msg_.shape = std::move(arg);
    return std::move(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

class Init_PredictedObject_kinematics_predicted_paths
{
public:
  explicit Init_PredictedObject_kinematics_predicted_paths(::lidar_cluster_detection::msg::PredictedObject & msg)
  : msg_(msg)
  {}
  Init_PredictedObject_shape kinematics_predicted_paths(::lidar_cluster_detection::msg::PredictedObject::_kinematics_predicted_paths_type arg)
  {
    msg_.kinematics_predicted_paths = std::move(arg);
    return Init_PredictedObject_shape(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

class Init_PredictedObject_kinematics_twist_with_covariance
{
public:
  explicit Init_PredictedObject_kinematics_twist_with_covariance(::lidar_cluster_detection::msg::PredictedObject & msg)
  : msg_(msg)
  {}
  Init_PredictedObject_kinematics_predicted_paths kinematics_twist_with_covariance(::lidar_cluster_detection::msg::PredictedObject::_kinematics_twist_with_covariance_type arg)
  {
    msg_.kinematics_twist_with_covariance = std::move(arg);
    return Init_PredictedObject_kinematics_predicted_paths(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

class Init_PredictedObject_kinematics_pose_with_covariance
{
public:
  explicit Init_PredictedObject_kinematics_pose_with_covariance(::lidar_cluster_detection::msg::PredictedObject & msg)
  : msg_(msg)
  {}
  Init_PredictedObject_kinematics_twist_with_covariance kinematics_pose_with_covariance(::lidar_cluster_detection::msg::PredictedObject::_kinematics_pose_with_covariance_type arg)
  {
    msg_.kinematics_pose_with_covariance = std::move(arg);
    return Init_PredictedObject_kinematics_twist_with_covariance(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

class Init_PredictedObject_classification
{
public:
  explicit Init_PredictedObject_classification(::lidar_cluster_detection::msg::PredictedObject & msg)
  : msg_(msg)
  {}
  Init_PredictedObject_kinematics_pose_with_covariance classification(::lidar_cluster_detection::msg::PredictedObject::_classification_type arg)
  {
    msg_.classification = std::move(arg);
    return Init_PredictedObject_kinematics_pose_with_covariance(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

class Init_PredictedObject_existence_probability
{
public:
  explicit Init_PredictedObject_existence_probability(::lidar_cluster_detection::msg::PredictedObject & msg)
  : msg_(msg)
  {}
  Init_PredictedObject_classification existence_probability(::lidar_cluster_detection::msg::PredictedObject::_existence_probability_type arg)
  {
    msg_.existence_probability = std::move(arg);
    return Init_PredictedObject_classification(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

class Init_PredictedObject_object_id
{
public:
  Init_PredictedObject_object_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PredictedObject_existence_probability object_id(::lidar_cluster_detection::msg::PredictedObject::_object_id_type arg)
  {
    msg_.object_id = std::move(arg);
    return Init_PredictedObject_existence_probability(msg_);
  }

private:
  ::lidar_cluster_detection::msg::PredictedObject msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::lidar_cluster_detection::msg::PredictedObject>()
{
  return lidar_cluster_detection::msg::builder::Init_PredictedObject_object_id();
}

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_OBJECT__BUILDER_HPP_
