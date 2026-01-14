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

#include <lidar_cluster_detection/msg/shape.hpp>
#include <geometry_msgs/msg/pose.hpp>
#include <lidar_cluster_detection/msg/detected_objects_with_feature.hpp>

#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

namespace lidar_cluster_detection
{

struct ShapeEstimationParams
{
  bool use_corrector = false;  // Use shape corrector
  bool use_filter = false;     // Use shape filter
  float min_size = 0.3;        // Minimum object size (m)
  float max_size = 20.0;       // Maximum object size (m)
};

class ShapeEstimator
{
public:
  explicit ShapeEstimator(const ShapeEstimationParams & params);
  ~ShapeEstimator() = default;

  // Estimate shape and pose for a single cluster
  bool estimateShapeAndPose(
    const pcl::PointCloud<pcl::PointXYZ> & cluster,
    lidar_cluster_detection::msg::Shape & shape,
    geometry_msgs::msg::Pose & pose);

  // Process all detected objects
  void process(lidar_cluster_detection::msg::DetectedObjectsWithFeature & objects);

private:
  ShapeEstimationParams params_;

  // Calculate bounding box using PCA
  bool calculateBoundingBox(
    const pcl::PointCloud<pcl::PointXYZ> & cluster,
    geometry_msgs::msg::Vector3 & dimensions,
    geometry_msgs::msg::Pose & pose);

  // Calculate oriented bounding box
  bool calculateOrientedBoundingBox(
    const pcl::PointCloud<pcl::PointXYZ> & cluster,
    geometry_msgs::msg::Vector3 & dimensions,
    geometry_msgs::msg::Pose & pose);

  // Simple size-based classification
  uint8_t classifyBySize(const geometry_msgs::msg::Vector3 & dimensions);
};

}  // namespace lidar_cluster_detection
