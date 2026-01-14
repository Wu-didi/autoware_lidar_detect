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

#include "lidar_cluster_detection/ground_segmentation.hpp"

#include <pcl_conversions/pcl_conversions.h>

#include <algorithm>
#include <cmath>
#include <vector>

namespace lidar_cluster_detection
{

GroundSegmentation::GroundSegmentation(const GroundSegmentationParams & params)
: params_(params)
{
  // Convert angles to radians
  radial_divider_angle_rad_ = params_.radial_divider_angle_deg * M_PI / 180.0;
  radial_dividers_num_ = std::ceil(2.0 * M_PI / radial_divider_angle_rad_);

  // Calculate slope ratios
  float global_slope_max_angle_rad = params_.global_slope_max_angle_deg * M_PI / 180.0;
  float local_slope_max_angle_rad = params_.local_slope_max_angle_deg * M_PI / 180.0;
  global_slope_max_ratio_ = std::tan(global_slope_max_angle_rad);
  local_slope_max_ratio_ = std::tan(local_slope_max_angle_rad);
}

float GroundSegmentation::calcDistance(const pcl::PointXYZ & p1, const pcl::PointXYZ & p2) const
{
  float dx = p1.x - p2.x;
  float dy = p1.y - p2.y;
  float dz = p1.z - p2.z;
  return std::sqrt(dx * dx + dy * dy + dz * dz);
}

float GroundSegmentation::calcRadius(const pcl::PointXYZ & point) const
{
  return std::sqrt(point.x * point.x + point.y * point.y);
}

int GroundSegmentation::getRadialDividerIndex(const pcl::PointXYZ & point) const
{
  float angle = std::atan2(point.y, point.x);
  if (angle < 0.0) {
    angle += 2.0 * M_PI;
  }
  int index = static_cast<int>(angle / radial_divider_angle_rad_);
  return std::min(index, radial_dividers_num_ - 1);
}

bool GroundSegmentation::isGroundPoint(
  const pcl::PointXYZ & prev_point,
  const pcl::PointXYZ & current_point,
  float prev_radius,
  float current_radius) const
{
  // Calculate height difference and distance
  float height_diff = current_point.z - prev_point.z;
  float radius_diff = current_radius - prev_radius;

  // Check if points are too far apart (discontinuity)
  if (radius_diff > params_.split_points_distance_tolerance) {
    // Use global slope for large gaps
    float slope = height_diff / radius_diff;
    return std::abs(slope) < global_slope_max_ratio_;
  } else {
    // Use local slope for nearby points
    float slope = height_diff / radius_diff;
    return std::abs(slope) < local_slope_max_ratio_;
  }
}

void GroundSegmentation::segment(
  const pcl::PointCloud<pcl::PointXYZ>::Ptr & input_cloud,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & ground_cloud,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & non_ground_cloud)
{
  // Clear output clouds
  ground_cloud->clear();
  non_ground_cloud->clear();

  if (input_cloud->empty()) {
    return;
  }

  // Organize points by radial division
  std::vector<std::vector<std::pair<float, size_t>>> radial_divisions(radial_dividers_num_);

  // Sort points into radial bins
  for (size_t i = 0; i < input_cloud->points.size(); ++i) {
    const auto & point = input_cloud->points[i];

    // Skip invalid points
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(point.z)) {
      continue;
    }

    float radius = calcRadius(point);

    // Skip points outside valid range
    if (radius < params_.min_distance || radius > params_.max_distance) {
      continue;
    }

    // Skip points above detection range
    if (point.z > params_.detection_range_z_max) {
      non_ground_cloud->points.push_back(point);
      continue;
    }

    int radial_index = getRadialDividerIndex(point);
    radial_divisions[radial_index].push_back(std::make_pair(radius, i));
  }

  // Process each radial division
  for (auto & division : radial_divisions) {
    if (division.empty()) {
      continue;
    }

    // Sort by radius (distance from sensor)
    std::sort(division.begin(), division.end());

    // First point is assumed to be ground
    size_t first_idx = division[0].second;
    const auto & first_point = input_cloud->points[first_idx];

    // Check if first point is close to ground level
    if (std::abs(first_point.z) < params_.non_ground_height_threshold) {
      ground_cloud->points.push_back(first_point);
    } else {
      non_ground_cloud->points.push_back(first_point);
    }

    // Process remaining points in this radial division
    for (size_t j = 1; j < division.size(); ++j) {
      size_t prev_idx = division[j - 1].second;
      size_t curr_idx = division[j].second;

      const auto & prev_point = input_cloud->points[prev_idx];
      const auto & curr_point = input_cloud->points[curr_idx];

      float prev_radius = division[j - 1].first;
      float curr_radius = division[j].first;

      // Check if current point is ground based on previous point
      if (isGroundPoint(prev_point, curr_point, prev_radius, curr_radius)) {
        // Additional check: height should be reasonable
        if (std::abs(curr_point.z) < params_.detection_range_z_max) {
          ground_cloud->points.push_back(curr_point);
        } else {
          non_ground_cloud->points.push_back(curr_point);
        }
      } else {
        // Check absolute height threshold
        if (curr_point.z > params_.non_ground_height_threshold) {
          non_ground_cloud->points.push_back(curr_point);
        } else {
          // Borderline case - use conservative approach
          ground_cloud->points.push_back(curr_point);
        }
      }
    }
  }

  // Set cloud properties
  ground_cloud->width = ground_cloud->points.size();
  ground_cloud->height = 1;
  ground_cloud->is_dense = false;

  non_ground_cloud->width = non_ground_cloud->points.size();
  non_ground_cloud->height = 1;
  non_ground_cloud->is_dense = false;
}

void GroundSegmentation::segment(
  const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input_msg,
  sensor_msgs::msg::PointCloud2 & non_ground_msg)
{
  // Convert ROS message to PCL
  pcl::PointCloud<pcl::PointXYZ>::Ptr input_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  pcl::fromROSMsg(*input_msg, *input_cloud);

  // Perform segmentation
  pcl::PointCloud<pcl::PointXYZ>::Ptr ground_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  pcl::PointCloud<pcl::PointXYZ>::Ptr non_ground_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  segment(input_cloud, ground_cloud, non_ground_cloud);

  // Convert non-ground cloud back to ROS message
  pcl::toROSMsg(*non_ground_cloud, non_ground_msg);
  non_ground_msg.header = input_msg->header;
}

}  // namespace lidar_cluster_detection
