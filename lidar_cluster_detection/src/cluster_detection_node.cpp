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

#include "cluster_detection_node.hpp"

#include "lidar_cluster_detection/utils.hpp"

#include <memory>
#include <vector>

namespace lidar_cluster_detection
{
ClusterDetectionNode::ClusterDetectionNode(const rclcpp::NodeOptions & options)
: Node("cluster_detection_node", options)
{
  // Declare parameters
  clustering_method_ = this->declare_parameter<std::string>("clustering_method", "standard");
  const bool use_height = this->declare_parameter<bool>("use_height", false);
  const int min_cluster_size = this->declare_parameter<int>("min_cluster_size", 10);
  const int max_cluster_size = this->declare_parameter<int>("max_cluster_size", 1000);
  const float tolerance = this->declare_parameter<float>("tolerance", 0.7);

  // Create clustering algorithm based on method
  if (clustering_method_ == "voxel_grid") {
    const float voxel_leaf_size = this->declare_parameter<float>("voxel_leaf_size", 0.3);
    const int min_points_number_per_voxel =
      this->declare_parameter<int>("min_points_number_per_voxel", 1);
    const int min_voxel_cluster_size_for_filtering =
      this->declare_parameter<int>("min_voxel_cluster_size_for_filtering", 65);
    const int max_points_per_voxel_in_large_cluster =
      this->declare_parameter<int>("max_points_per_voxel_in_large_cluster", 10);
    const int max_voxel_cluster_for_output =
      this->declare_parameter<int>("max_voxel_cluster_for_output", 800);

    cluster_ = std::make_shared<VoxelGridBasedEuclideanCluster>(
      use_height, min_cluster_size, max_cluster_size, tolerance, voxel_leaf_size,
      min_points_number_per_voxel, min_voxel_cluster_size_for_filtering,
      max_points_per_voxel_in_large_cluster, max_voxel_cluster_for_output);

    RCLCPP_INFO(this->get_logger(), "Using Voxel Grid-based Euclidean Clustering");
  } else {
    cluster_ = std::make_shared<EuclideanCluster>(use_height, min_cluster_size, max_cluster_size, tolerance);
    RCLCPP_INFO(this->get_logger(), "Using Standard Euclidean Clustering");
  }

  // Create subscribers and publishers
  using std::placeholders::_1;
  pointcloud_sub_ = this->create_subscription<sensor_msgs::msg::PointCloud2>(
    "input", rclcpp::SensorDataQoS().keep_last(1),
    std::bind(&ClusterDetectionNode::onPointCloud, this, _1));

  cluster_pub_ = this->create_publisher<lidar_cluster_detection::msg::DetectedObjectsWithFeature>(
    "output", rclcpp::QoS{1});
  debug_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>("debug/clusters", 1);

  RCLCPP_INFO(this->get_logger(), "Cluster Detection Node initialized");
}

void ClusterDetectionNode::onPointCloud(
  const sensor_msgs::msg::PointCloud2::ConstSharedPtr input_msg)
{
  // Check for empty point cloud
  if (input_msg->data.empty() || input_msg->width == 0 || input_msg->height == 0) {
    RCLCPP_DEBUG(get_logger(), "Empty point cloud received, skipping processing");
    return;
  }

  // Perform clustering
  lidar_cluster_detection::msg::DetectedObjectsWithFeature output;

  if (clustering_method_ == "voxel_grid") {
    // Voxel grid method works directly with ROS messages
    cluster_->cluster(input_msg, output);
  } else {
    // Standard method uses PCL
    pcl::PointCloud<pcl::PointXYZ>::Ptr raw_pointcloud_ptr(new pcl::PointCloud<pcl::PointXYZ>);
    pcl::fromROSMsg(*input_msg, *raw_pointcloud_ptr);

    std::vector<pcl::PointCloud<pcl::PointXYZ>> clusters;
    cluster_->cluster(raw_pointcloud_ptr, clusters);

    convertPointCloudClusters2Msg(input_msg->header, clusters, output);
  }

  // Publish results
  cluster_pub_->publish(output);

  // Publish debug visualization
  if (debug_pub_->get_subscription_count() >= 1) {
    sensor_msgs::msg::PointCloud2 debug;
    convertObjectMsg2SensorMsg(output, debug);
    debug_pub_->publish(debug);
  }

  RCLCPP_DEBUG(get_logger(), "Detected %zu clusters", output.feature_objects.size());
}

}  // namespace lidar_cluster_detection

#include <rclcpp_components/register_node_macro.hpp>

RCLCPP_COMPONENTS_REGISTER_NODE(lidar_cluster_detection::ClusterDetectionNode)
