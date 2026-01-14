// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from lidar_cluster_detection:msg/PredictedObjects.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_OBJECTS__TRAITS_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_OBJECTS__TRAITS_HPP_

#include "lidar_cluster_detection/msg/detail/predicted_objects__struct.hpp"
#include <stdint.h>
#include <rosidl_runtime_cpp/traits.hpp>
#include <sstream>
#include <string>
#include <type_traits>

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'objects'
#include "lidar_cluster_detection/msg/detail/predicted_object__traits.hpp"

namespace rosidl_generator_traits
{

inline void to_yaml(
  const lidar_cluster_detection::msg::PredictedObjects & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_yaml(msg.header, out, indentation + 2);
  }

  // member: objects
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.objects.size() == 0) {
      out << "objects: []\n";
    } else {
      out << "objects:\n";
      for (auto item : msg.objects) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const lidar_cluster_detection::msg::PredictedObjects & msg)
{
  std::ostringstream out;
  to_yaml(msg, out);
  return out.str();
}

template<>
inline const char * data_type<lidar_cluster_detection::msg::PredictedObjects>()
{
  return "lidar_cluster_detection::msg::PredictedObjects";
}

template<>
inline const char * name<lidar_cluster_detection::msg::PredictedObjects>()
{
  return "lidar_cluster_detection/msg/PredictedObjects";
}

template<>
struct has_fixed_size<lidar_cluster_detection::msg::PredictedObjects>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<lidar_cluster_detection::msg::PredictedObjects>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<lidar_cluster_detection::msg::PredictedObjects>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__PREDICTED_OBJECTS__TRAITS_HPP_
