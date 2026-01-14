// Copyright 2021 Tier IV, Inc.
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

#include <sensor_msgs/msg/point_cloud2.hpp>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

#include <vector>

namespace lidar_cluster_detection
{

struct GroundSegmentationParams
{
  // Radial division parameters
  float radial_divider_angle_deg = 1.0;  // Angle resolution for radial division

  // Slope thresholds
  float global_slope_max_angle_deg = 10.0;  // Maximum global slope angle
  float local_slope_max_angle_deg = 13.0;   // Maximum local slope angle

  // Height thresholds
  float non_ground_height_threshold = 0.20;  // Minimum height to be non-ground
  float detection_range_z_max = 2.5;         // Maximum z range for detection

  // Grid parameters
  float grid_size_m = 0.1;  // Grid cell size in meters

  // Distance parameters
  float split_points_distance_tolerance = 0.2;  // Distance tolerance for splitting points
  float min_distance = 0.5;   // Minimum distance from sensor
  float max_distance = 100.0; // Maximum distance from sensor
};

class GroundSegmentation
{
public:
  explicit GroundSegmentation(const GroundSegmentationParams & params);
  ~GroundSegmentation() = default;

  // Process point cloud and separate ground/non-ground points
  void segment(
    const pcl::PointCloud<pcl::PointXYZ>::Ptr & input_cloud,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & ground_cloud,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & non_ground_cloud);

  // Process ROS message directly
  void segment(
    const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input_msg,
    sensor_msgs::msg::PointCloud2 & non_ground_msg);

private:
  GroundSegmentationParams params_;

  // Radial division
  int radial_dividers_num_;
  float radial_divider_angle_rad_;

  // Slope ratios
  float global_slope_max_ratio_;
  float local_slope_max_ratio_;

  // Helper functions
  float calcDistance(const pcl::PointXYZ & p1, const pcl::PointXYZ & p2) const;
  float calcRadius(const pcl::PointXYZ & point) const;
  int getRadialDividerIndex(const pcl::PointXYZ & point) const;
  bool isGroundPoint(
    const pcl::PointXYZ & prev_point,
    const pcl::PointXYZ & current_point,
    float prev_radius,
    float current_radius) const;
};

}  // namespace lidar_cluster_detection
