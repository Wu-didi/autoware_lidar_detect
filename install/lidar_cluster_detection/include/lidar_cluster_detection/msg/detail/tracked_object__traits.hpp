// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from lidar_cluster_detection:msg/TrackedObject.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECT__TRAITS_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECT__TRAITS_HPP_

#include "lidar_cluster_detection/msg/detail/tracked_object__struct.hpp"
#include <stdint.h>
#include <rosidl_runtime_cpp/traits.hpp>
#include <sstream>
#include <string>
#include <type_traits>

// Include directives for member types
// Member 'object_id'
#include "unique_identifier_msgs/msg/detail/uuid__traits.hpp"
// Member 'classification'
#include "lidar_cluster_detection/msg/detail/object_classification__traits.hpp"
// Member 'kinematics_pose_with_covariance'
#include "geometry_msgs/msg/detail/pose_with_covariance__traits.hpp"
// Member 'kinematics_twist_with_covariance'
#include "geometry_msgs/msg/detail/twist_with_covariance__traits.hpp"
// Member 'shape'
#include "lidar_cluster_detection/msg/detail/shape__traits.hpp"

namespace rosidl_generator_traits
{

inline void to_yaml(
  const lidar_cluster_detection::msg::TrackedObject & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: object_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object_id:\n";
    to_yaml(msg.object_id, out, indentation + 2);
  }

  // member: existence_probability
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "existence_probability: ";
    value_to_yaml(msg.existence_probability, out);
    out << "\n";
  }

  // member: classification
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.classification.size() == 0) {
      out << "classification: []\n";
    } else {
      out << "classification:\n";
      for (auto item : msg.classification) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: kinematics_pose_with_covariance
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "kinematics_pose_with_covariance:\n";
    to_yaml(msg.kinematics_pose_with_covariance, out, indentation + 2);
  }

  // member: kinematics_twist_with_covariance
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "kinematics_twist_with_covariance:\n";
    to_yaml(msg.kinematics_twist_with_covariance, out, indentation + 2);
  }

  // member: shape
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "shape:\n";
    to_yaml(msg.shape, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const lidar_cluster_detection::msg::TrackedObject & msg)
{
  std::ostringstream out;
  to_yaml(msg, out);
  return out.str();
}

template<>
inline const char * data_type<lidar_cluster_detection::msg::TrackedObject>()
{
  return "lidar_cluster_detection::msg::TrackedObject";
}

template<>
inline const char * name<lidar_cluster_detection::msg::TrackedObject>()
{
  return "lidar_cluster_detection/msg/TrackedObject";
}

template<>
struct has_fixed_size<lidar_cluster_detection::msg::TrackedObject>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<lidar_cluster_detection::msg::TrackedObject>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<lidar_cluster_detection::msg::TrackedObject>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__TRACKED_OBJECT__TRAITS_HPP_
