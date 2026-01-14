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

#include "lidar_cluster_detection/euclidean_cluster.hpp"
#include "lidar_cluster_detection/voxel_grid_based_euclidean_cluster.hpp"
#include "lidar_cluster_detection/ground_segmentation.hpp"
#include "lidar_cluster_detection/shape_estimator.hpp"
#include "lidar_cluster_detection/simple_tracker.hpp"
#include "lidar_cluster_detection/simple_predictor.hpp"
#include "lidar_cluster_detection/pointcloud_preprocessor.hpp"

#include <rclcpp/rclcpp.hpp>

#include <lidar_cluster_detection/msg/detected_objects.hpp>
#include <lidar_cluster_detection/msg/tracked_objects.hpp>
#include <lidar_cluster_detection/msg/predicted_objects.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <lidar_cluster_detection/msg/detected_objects_with_feature.hpp>

#include <memory>
#include <string>

namespace lidar_cluster_detection
{

class LidarPerceptionNode : public rclcpp::Node
{
public:
  explicit LidarPerceptionNode(const rclcpp::NodeOptions & options);

private:
  // Callback for input point cloud
  void onPointCloud(sensor_msgs::msg::PointCloud2::ConstSharedPtr input_msg);

  // Processing pipeline
  void processGroundSegmentation(
    const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input,
    sensor_msgs::msg::PointCloud2 & non_ground);

  void processClustering(
    const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input,
    lidar_cluster_detection::msg::DetectedObjectsWithFeature & clusters);

  void processShapeEstimation(
    lidar_cluster_detection::msg::DetectedObjectsWithFeature & objects);

  // Convert to final output format
  lidar_cluster_detection::msg::DetectedObjects convertToDetectedObjects(
    const lidar_cluster_detection::msg::DetectedObjectsWithFeature & input);

  // Module instances
  std::shared_ptr<PointCloudPreprocessor> preprocessor_;
  std::shared_ptr<GroundSegmentation> ground_segmentation_;
  std::shared_ptr<EuclideanClusterInterface> clustering_;
  std::shared_ptr<ShapeEstimator> shape_estimator_;
  std::shared_ptr<SimpleTracker> tracker_;
  std::shared_ptr<SimplePredictor> predictor_;

  // ROS interfaces
  rclcpp::Subscription<sensor_msgs::msg::PointCloud2>::SharedPtr pointcloud_sub_;
  rclcpp::Publisher<lidar_cluster_detection::msg::PredictedObjects>::SharedPtr objects_pub_;

  // Debug publishers
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr filtered_cloud_pub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr non_ground_pub_;
  rclcpp::Publisher<lidar_cluster_detection::msg::DetectedObjectsWithFeature>::SharedPtr clusters_pub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr debug_clusters_pub_;
  rclcpp::Publisher<lidar_cluster_detection::msg::DetectedObjects>::SharedPtr detected_objects_pub_;
  rclcpp::Publisher<lidar_cluster_detection::msg::TrackedObjects>::SharedPtr tracked_objects_pub_;

  // Parameters
  std::string clustering_method_;
  bool enable_preprocessing_;
  bool enable_ground_segmentation_;
  bool enable_shape_estimation_;
  bool enable_tracking_;
  bool enable_prediction_;
  bool publish_debug_topics_;
};

}  // namespace lidar_cluster_detection
