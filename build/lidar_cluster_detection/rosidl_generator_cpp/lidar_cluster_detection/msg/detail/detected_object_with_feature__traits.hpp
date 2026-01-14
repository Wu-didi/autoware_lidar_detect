// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from lidar_cluster_detection:msg/DetectedObjectWithFeature.idl
// generated code does not contain a copyright notice

#ifndef LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__TRAITS_HPP_
#define LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__TRAITS_HPP_

#include "lidar_cluster_detection/msg/detail/detected_object_with_feature__struct.hpp"
#include <stdint.h>
#include <rosidl_runtime_cpp/traits.hpp>
#include <sstream>
#include <string>
#include <type_traits>

// Include directives for member types
// Member 'object'
#include "lidar_cluster_detection/msg/detail/detected_object__traits.hpp"
// Member 'feature'
#include "sensor_msgs/msg/detail/point_cloud2__traits.hpp"

namespace rosidl_generator_traits
{

inline void to_yaml(
  const lidar_cluster_detection::msg::DetectedObjectWithFeature & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: object
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "object:\n";
    to_yaml(msg.object, out, indentation + 2);
  }

  // member: feature
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "feature:\n";
    to_yaml(msg.feature, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const lidar_cluster_detection::msg::DetectedObjectWithFeature & msg)
{
  std::ostringstream out;
  to_yaml(msg, out);
  return out.str();
}

template<>
inline const char * data_type<lidar_cluster_detection::msg::DetectedObjectWithFeature>()
{
  return "lidar_cluster_detection::msg::DetectedObjectWithFeature";
}

template<>
inline const char * name<lidar_cluster_detection::msg::DetectedObjectWithFeature>()
{
  return "lidar_cluster_detection/msg/DetectedObjectWithFeature";
}

template<>
struct has_fixed_size<lidar_cluster_detection::msg::DetectedObjectWithFeature>
  : std::integral_constant<bool, has_fixed_size<lidar_cluster_detection::msg::DetectedObject>::value && has_fixed_size<sensor_msgs::msg::PointCloud2>::value> {};

template<>
struct has_bounded_size<lidar_cluster_detection::msg::DetectedObjectWithFeature>
  : std::integral_constant<bool, has_bounded_size<lidar_cluster_detection::msg::DetectedObject>::value && has_bounded_size<sensor_msgs::msg::PointCloud2>::value> {};

template<>
struct is_message<lidar_cluster_detection::msg::DetectedObjectWithFeature>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // LIDAR_CLUSTER_DETECTION__MSG__DETAIL__DETECTED_OBJECT_WITH_FEATURE__TRAITS_HPP_
