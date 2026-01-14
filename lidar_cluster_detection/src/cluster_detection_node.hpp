// Copyright 2020 Tier IV, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include "lidar_cluster_detection/euclidean_cluster.hpp"
#include "lidar_cluster_detection/voxel_grid_based_euclidean_cluster.hpp"

#include <rclcpp/rclcpp.hpp>

#include <geometry_msgs/msg/pose_stamped.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <lidar_cluster_detection/msg/detected_objects_with_feature.hpp>

#include <chrono>
#include <memory>

namespace lidar_cluster_detection
{
class ClusterDetectionNode : public rclcpp::Node
{
public:
  explicit ClusterDetectionNode(const rclcpp::NodeOptions & options);

private:
  void onPointCloud(sensor_msgs::msg::PointCloud2::ConstSharedPtr input_msg);

  rclcpp::Subscription<sensor_msgs::msg::PointCloud2>::SharedPtr pointcloud_sub_;
  rclcpp::Publisher<lidar_cluster_detection::msg::DetectedObjectsWithFeature>::SharedPtr cluster_pub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr debug_pub_;

  std::shared_ptr<EuclideanClusterInterface> cluster_;
  std::string clustering_method_;
};

}  // namespace lidar_cluster_detection
