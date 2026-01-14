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

#include "lidar_cluster_detection/pointcloud_preprocessor.hpp"

#include <pcl_conversions/pcl_conversions.h>

#include <Eigen/Core>

namespace lidar_cluster_detection
{

PointCloudPreprocessor::PointCloudPreprocessor(const PointCloudPreprocessorParams & params)
: params_(params)
{
}

void PointCloudPreprocessor::process(
  const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input,
  sensor_msgs::msg::PointCloud2 & output)
{
  // Convert ROS message to PCL
  pcl::PointCloud<pcl::PointXYZ>::Ptr current_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  pcl::PointCloud<pcl::PointXYZ>::Ptr temp_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  pcl::fromROSMsg(*input, *current_cloud);

  // Return if input cloud is empty
  if (current_cloud->empty()) {
    pcl::toROSMsg(*current_cloud, output);
    output.header = input->header;
    return;
  }

  // Apply filters in optimal order (fastest to slowest)

  // 1. Ego vehicle mask (if enabled)
  if (params_.enable_ego_vehicle_mask) {
    applyEgoVehicleMask(current_cloud, temp_cloud);
    current_cloud.swap(temp_cloud);
    temp_cloud->clear();
  }

  // 2. ROI crop box (if enabled)
  if (params_.enable_crop_box) {
    applyCropBox(current_cloud, temp_cloud);
    current_cloud.swap(temp_cloud);
    temp_cloud->clear();
  }

  // 3. Outlier removal (if enabled)
  if (params_.enable_outlier_removal) {
    applyOutlierRemoval(current_cloud, temp_cloud);
    current_cloud.swap(temp_cloud);
    temp_cloud->clear();
  }

  // Convert back to ROS message
  pcl::toROSMsg(*current_cloud, output);
  output.header = input->header;
}

void PointCloudPreprocessor::applyCropBox(
  const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & output)
{
  pcl::CropBox<pcl::PointXYZ> crop_box;

  // Set the bounding box limits
  Eigen::Vector4f min_point(
    params_.roi_min_x,
    params_.roi_min_y,
    params_.roi_min_z,
    1.0f);
  Eigen::Vector4f max_point(
    params_.roi_max_x,
    params_.roi_max_y,
    params_.roi_max_z,
    1.0f);

  crop_box.setMin(min_point);
  crop_box.setMax(max_point);
  crop_box.setInputCloud(input);
  crop_box.filter(*output);
}

void PointCloudPreprocessor::applyEgoVehicleMask(
  const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & output)
{
  // Check if ego mask ranges are valid
  if (params_.ego_mask_x_range.size() != 2 ||
      params_.ego_mask_y_range.size() != 2 ||
      params_.ego_mask_z_range.size() != 2)
  {
    // Invalid range, skip filtering
    *output = *input;
    return;
  }

  pcl::CropBox<pcl::PointXYZ> ego_mask;

  // Set the ego vehicle bounding box
  Eigen::Vector4f ego_min(
    params_.ego_mask_x_range[0],
    params_.ego_mask_y_range[0],
    params_.ego_mask_z_range[0],
    1.0f);
  Eigen::Vector4f ego_max(
    params_.ego_mask_x_range[1],
    params_.ego_mask_y_range[1],
    params_.ego_mask_z_range[1],
    1.0f);

  ego_mask.setMin(ego_min);
  ego_mask.setMax(ego_max);
  ego_mask.setNegative(true);  // Remove points INSIDE the box
  ego_mask.setInputCloud(input);
  ego_mask.filter(*output);
}

void PointCloudPreprocessor::applyOutlierRemoval(
  const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & output)
{
  if (params_.outlier_removal_method == "radius") {
    applyRadiusOutlierRemoval(input, output);
  } else if (params_.outlier_removal_method == "statistical") {
    applyStatisticalOutlierRemoval(input, output);
  } else {
    // Unknown method, skip filtering
    *output = *input;
  }
}

void PointCloudPreprocessor::applyRadiusOutlierRemoval(
  const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & output)
{
  pcl::RadiusOutlierRemoval<pcl::PointXYZ> ror;

  ror.setInputCloud(input);
  ror.setRadiusSearch(params_.radius_search_radius);
  ror.setMinNeighborsInRadius(params_.radius_search_points);
  ror.filter(*output);
}

void PointCloudPreprocessor::applyStatisticalOutlierRemoval(
  const pcl::PointCloud<pcl::PointXYZ>::Ptr & input,
  pcl::PointCloud<pcl::PointXYZ>::Ptr & output)
{
  pcl::StatisticalOutlierRemoval<pcl::PointXYZ> sor;

  sor.setInputCloud(input);
  sor.setMeanK(params_.statistical_mean_k);
  sor.setStddevMulThresh(params_.statistical_std_dev_mul);
  sor.filter(*output);
}

}  // namespace lidar_cluster_detection
