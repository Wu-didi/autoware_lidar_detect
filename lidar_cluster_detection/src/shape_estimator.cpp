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

#include "lidar_cluster_detection/shape_estimator.hpp"

#include <lidar_cluster_detection/msg/object_classification.hpp>
#include <pcl/common/common.h>
#include <pcl/common/pca.h>
#include <pcl_conversions/pcl_conversions.h>

#include <Eigen/Core>
#include <Eigen/Geometry>

namespace lidar_cluster_detection
{

ShapeEstimator::ShapeEstimator(const ShapeEstimationParams & params)
: params_(params)
{
}

bool ShapeEstimator::calculateBoundingBox(
  const pcl::PointCloud<pcl::PointXYZ> & cluster,
  geometry_msgs::msg::Vector3 & dimensions,
  geometry_msgs::msg::Pose & pose)
{
  if (cluster.empty()) {
    return false;
  }

  // Find min/max points
  pcl::PointXYZ min_pt, max_pt;
  pcl::getMinMax3D(cluster, min_pt, max_pt);

  // Calculate dimensions
  dimensions.x = max_pt.x - min_pt.x;
  dimensions.y = max_pt.y - min_pt.y;
  dimensions.z = max_pt.z - min_pt.z;

  // Calculate center
  pose.position.x = (max_pt.x + min_pt.x) / 2.0;
  pose.position.y = (max_pt.y + min_pt.y) / 2.0;
  pose.position.z = (max_pt.z + min_pt.z) / 2.0;

  // No rotation for axis-aligned box
  pose.orientation.x = 0.0;
  pose.orientation.y = 0.0;
  pose.orientation.z = 0.0;
  pose.orientation.w = 1.0;

  return true;
}

bool ShapeEstimator::calculateOrientedBoundingBox(
  const pcl::PointCloud<pcl::PointXYZ> & cluster,
  geometry_msgs::msg::Vector3 & dimensions,
  geometry_msgs::msg::Pose & pose)
{
  if (cluster.size() < 3) {
    // Not enough points for PCA, use axis-aligned box
    return calculateBoundingBox(cluster, dimensions, pose);
  }

  // Perform PCA
  pcl::PCA<pcl::PointXYZ> pca;
  pca.setInputCloud(cluster.makeShared());

  // Get eigenvectors (principal components)
  Eigen::Matrix3f eigenvectors = pca.getEigenVectors();
  Eigen::Vector4f centroid = pca.getMean();

  // Transform points to PCA coordinate system
  pcl::PointCloud<pcl::PointXYZ> transformed_cloud;
  pca.project(cluster, transformed_cloud);

  // Find min/max in PCA space
  pcl::PointXYZ min_pt, max_pt;
  pcl::getMinMax3D(transformed_cloud, min_pt, max_pt);

  // Calculate dimensions in PCA space
  float length = max_pt.x - min_pt.x;
  float width = max_pt.y - min_pt.y;
  float height = max_pt.z - min_pt.z;

  // Ensure length > width (convention)
  if (width > length) {
    std::swap(length, width);
    // Swap corresponding eigenvectors
    Eigen::Vector3f temp = eigenvectors.col(0);
    eigenvectors.col(0) = eigenvectors.col(1);
    eigenvectors.col(1) = temp;
  }

  dimensions.x = length;
  dimensions.y = width;
  dimensions.z = height;

  // Set position (centroid)
  pose.position.x = centroid[0];
  pose.position.y = centroid[1];
  pose.position.z = centroid[2];

  // Convert eigenvectors to quaternion
  // Create rotation matrix from eigenvectors
  Eigen::Matrix3f rotation_matrix;
  rotation_matrix.col(0) = eigenvectors.col(0);  // x-axis (length direction)
  rotation_matrix.col(1) = eigenvectors.col(1);  // y-axis (width direction)
  rotation_matrix.col(2) = eigenvectors.col(2);  // z-axis (height direction)

  // Ensure right-handed coordinate system
  if (rotation_matrix.determinant() < 0) {
    rotation_matrix.col(2) = -rotation_matrix.col(2);
  }

  // Convert to quaternion
  Eigen::Quaternionf quat(rotation_matrix);
  quat.normalize();

  pose.orientation.x = quat.x();
  pose.orientation.y = quat.y();
  pose.orientation.z = quat.z();
  pose.orientation.w = quat.w();

  return true;
}

uint8_t ShapeEstimator::classifyBySize(const geometry_msgs::msg::Vector3 & dimensions)
{
  // Simple size-based classification
  float max_dim = std::max({dimensions.x, dimensions.y, dimensions.z});
  float min_dim = std::min({dimensions.x, dimensions.y, dimensions.z});

  // Pedestrian: small and roughly cylindrical
  if (max_dim < 2.0 && min_dim < 1.0) {
    return lidar_cluster_detection::msg::ObjectClassification::PEDESTRIAN;
  }

  // Bicycle/Motorcycle: small and elongated
  if (max_dim < 3.0 && dimensions.z < 2.0) {
    return lidar_cluster_detection::msg::ObjectClassification::BICYCLE;
  }

  // Car: medium size
  if (max_dim < 6.0 && dimensions.z < 2.5) {
    return lidar_cluster_detection::msg::ObjectClassification::CAR;
  }

  // Truck/Bus: large
  if (max_dim < 15.0) {
    return lidar_cluster_detection::msg::ObjectClassification::TRUCK;
  }

  // Default: unknown
  return lidar_cluster_detection::msg::ObjectClassification::UNKNOWN;
}

bool ShapeEstimator::estimateShapeAndPose(
  const pcl::PointCloud<pcl::PointXYZ> & cluster,
  lidar_cluster_detection::msg::Shape & shape,
  geometry_msgs::msg::Pose & pose)
{
  if (cluster.empty()) {
    return false;
  }

  geometry_msgs::msg::Vector3 dimensions;

  // Calculate oriented bounding box using PCA
  if (!calculateOrientedBoundingBox(cluster, dimensions, pose)) {
    return false;
  }

  // Filter by size
  float max_dim = std::max({dimensions.x, dimensions.y, dimensions.z});
  if (max_dim < params_.min_size || max_dim > params_.max_size) {
    return false;
  }

  // Set shape type and dimensions
  shape.type = lidar_cluster_detection::msg::Shape::BOUNDING_BOX;
  shape.dimensions.x = dimensions.x;
  shape.dimensions.y = dimensions.y;
  shape.dimensions.z = dimensions.z;

  return true;
}

void ShapeEstimator::process(lidar_cluster_detection::msg::DetectedObjectsWithFeature & objects)
{
  for (auto & feature_object : objects.feature_objects) {
    // Convert cluster to PCL
    pcl::PointCloud<pcl::PointXYZ> cluster;
    pcl::fromROSMsg(feature_object.feature, cluster);

    // Estimate shape and pose
    lidar_cluster_detection::msg::Shape shape;
    geometry_msgs::msg::Pose pose;

    if (estimateShapeAndPose(cluster, shape, pose)) {
      // Update object with shape and pose
      feature_object.object.shape = shape;
      feature_object.object.kinematics_pose_with_covariance.pose = pose;

      // Simple classification based on size
      if (feature_object.object.classification.empty()) {
        lidar_cluster_detection::msg::ObjectClassification classification;
        classification.label = classifyBySize(shape.dimensions);
        classification.probability = 0.5;  // Low confidence for size-based classification
        feature_object.object.classification.push_back(classification);
      }
    }
  }
}

}  // namespace lidar_cluster_detection
