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

#ifndef LIDAR_CLUSTER_DETECTION__POINTCLOUD_PREPROCESSOR_HPP_
#define LIDAR_CLUSTER_DETECTION__POINTCLOUD_PREPROCESSOR_HPP_

#include <sensor_msgs/msg/point_cloud2.hpp>

#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/filters/crop_box.h>
#include <pcl/filters/radius_outlier_removal.h>
#include <pcl/filters/statistical_outlier_removal.h>

#include <string>
#include <vector>

namespace lidar_cluster_detection
{

struct PointCloudPreprocessorParams
{
  // ROI Crop Box parameters
  bool enable_crop_box = true;
  float roi_min_x = -50.0f;
  float roi_max_x = 50.0f;
  float roi_min_y = -50.0f;
  float roi_max_y = 50.0f;
  float roi_min_z = -2.0f;
  float roi_max_z = 5.0f;

  // Outlier Removal parameters
  bool enable_outlier_removal = true;
  std::string outlier_removal_method = "radius";  // "radius" or "statistical"

  // Radius Outlier Removal
  int radius_search_points = 5;      // MinNeighborsInRadius
  double radius_search_radius = 0.5; // RadiusSearch in meters

  // Statistical Outlier Removal
  int statistical_mean_k = 50;           // MeanK neighbors
  double statistical_std_dev_mul = 1.0;  // StddevMulThresh

  // Ego Vehicle Mask (self-occlusion removal)
  bool enable_ego_vehicle_mask = true;
  std::vector<float> ego_mask_x_range = {-1.0f, 2.5f};  // [min, max]
  std::vector<float> ego_mask_y_range = {-1.0f, 1.0f};
  std::vector<float> ego_mask_z_range = {-2.0f, 0.5f};
};

class PointCloudPreprocessor
{
public:
  explicit PointCloudPreprocessor(const PointCloudPreprocessorParams & params);

  /**
   * @brief Process input point cloud with filters
   * @param input Input PointCloud2 message
   * @param output Filtered PointCloud2 message
   */
  void process(
    const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input,
    sensor_msgs::msg::PointCloud2 & output);

private:
  PointCloudPreprocessorParams params_;

  /**
   * @brief Apply ROI crop box filter
   * @param input Input point cloud
   * @param output Filtered point cloud
   */
  void applyCropBox(
    const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & output);

  /**
   * @brief Apply ego vehicle mask (remove points inside vehicle body)
   * @param input Input point cloud
   * @param output Filtered point cloud
   */
  void applyEgoVehicleMask(
    const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & output);

  /**
   * @brief Apply outlier removal filter
   * @param input Input point cloud
   * @param output Filtered point cloud
   */
  void applyOutlierRemoval(
    const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & output);

  /**
   * @brief Apply radius outlier removal
   * @param input Input point cloud
   * @param output Filtered point cloud
   */
  void applyRadiusOutlierRemoval(
    const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & output);

  /**
   * @brief Apply statistical outlier removal
   * @param input Input point cloud
   * @param output Filtered point cloud
   */
  void applyStatisticalOutlierRemoval(
    const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
    pcl::PointCloud<pcl::PointXYZ>::Ptr & output);
};

}  // namespace lidar_cluster_detection

#endif  // LIDAR_CLUSTER_DETECTION__POINTCLOUD_PREPROCESSOR_HPP_
