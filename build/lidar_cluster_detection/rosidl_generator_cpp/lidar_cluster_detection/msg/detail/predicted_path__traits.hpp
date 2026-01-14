// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from lidar_cluster_detection:msg/PredictedPath.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__TRAITS_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__TRAITS_HPP_

#include "lidar_cluster_detection/msg/detail/predicted_path__struct.hpp"
#include <stdint.h>
#include <rosidl_runtime_cpp/traits.hpp>
#include <sstream>
#include <string>
#include <type_traits>

// Include directives for member types
// Member 'path'
#include "geometry_msgs/msg/detail/pose__traits.hpp"
// Member 'time_step'
#include "builtin_interfaces/msg/detail/duration__traits.hpp"

namespace rosidl_generator_traits
{

inline void to_yaml(
  const lidar_cluster_detection::msg::PredictedPath & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: path
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.path.size() == 0) {
      out << "path: []\n";
    } else {
      out << "path:\n";
      for (auto item : msg.path) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: confidence
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "confidence: ";
    value_to_yaml(msg.confidence, out);
    out << "\n";
  }

  // member: time_step
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "time_step:\n";
    to_yaml(msg.time_step, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const lidar_cluster_detection::msg::PredictedPath & msg)
{
  std::ostringstream out;
  to_yaml(msg, out);
  return out.str();
}

template<>
inline const char * data_type<lidar_cluster_detection::msg::PredictedPath>()
{
  return "lidar_cluster_detection::msg::PredictedPath";
}

template<>
inline const char * name<lidar_cluster_detection::msg::PredictedPath>()
{
  return "lidar_cluster_detection/msg/PredictedPath";
}

template<>
struct has_fixed_size<lidar_cluster_detection::msg::PredictedPath>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<lidar_cluster_detection::msg::PredictedPath>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<lidar_cluster_detection::msg::PredictedPath>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_PATH__TRAITS_HPP_
