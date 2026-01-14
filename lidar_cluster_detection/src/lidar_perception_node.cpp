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

#include "lidar_perception_node.hpp"

#include "lidar_cluster_detection/utils.hpp"

#include <pcl_conversions/pcl_conversions.h>

#include <memory>
#include <vector>

namespace lidar_cluster_detection
{

LidarPerceptionNode::LidarPerceptionNode(const rclcpp::NodeOptions & options)
: Node("lidar_perception_node", options)
{
  // Declare parameters
  clustering_method_ = this->declare_parameter<std::string>("clustering_method", "standard");
  enable_preprocessing_ = this->declare_parameter<bool>("enable_preprocessing", true);
  enable_ground_segmentation_ = this->declare_parameter<bool>("enable_ground_segmentation", true);
  enable_shape_estimation_ = this->declare_parameter<bool>("enable_shape_estimation", true);
  enable_tracking_ = this->declare_parameter<bool>("enable_tracking", true);
  enable_prediction_ = this->declare_parameter<bool>("enable_prediction", true);
  publish_debug_topics_ = this->declare_parameter<bool>("publish_debug_topics", true);

  // Initialize point cloud preprocessing
  if (enable_preprocessing_) {
    PointCloudPreprocessorParams preproc_params;

    // ROI Crop Box parameters
    preproc_params.enable_crop_box =
      this->declare_parameter<bool>("preprocessing.crop_box.enable", true);
    preproc_params.roi_min_x =
      this->declare_parameter<float>("preprocessing.crop_box.min_x", -50.0);
    preproc_params.roi_max_x =
      this->declare_parameter<float>("preprocessing.crop_box.max_x", 50.0);
    preproc_params.roi_min_y =
      this->declare_parameter<float>("preprocessing.crop_box.min_y", -50.0);
    preproc_params.roi_max_y =
      this->declare_parameter<float>("preprocessing.crop_box.max_y", 50.0);
    preproc_params.roi_min_z =
      this->declare_parameter<float>("preprocessing.crop_box.min_z", -2.0);
    preproc_params.roi_max_z =
      this->declare_parameter<float>("preprocessing.crop_box.max_z", 5.0);

    // Outlier Removal parameters
    preproc_params.enable_outlier_removal =
      this->declare_parameter<bool>("preprocessing.outlier_removal.enable", true);
    preproc_params.outlier_removal_method =
      this->declare_parameter<std::string>("preprocessing.outlier_removal.method", "radius");
    preproc_params.radius_search_points =
      this->declare_parameter<int>("preprocessing.outlier_removal.radius_search_points", 5);
    preproc_params.radius_search_radius =
      this->declare_parameter<double>("preprocessing.outlier_removal.radius_search_radius", 0.5);
    preproc_params.statistical_mean_k =
      this->declare_parameter<int>("preprocessing.outlier_removal.statistical_mean_k", 50);
    preproc_params.statistical_std_dev_mul =
      this->declare_parameter<double>("preprocessing.outlier_removal.statistical_std_dev_mul", 1.0);

    // Ego Vehicle Mask parameters
    preproc_params.enable_ego_vehicle_mask =
      this->declare_parameter<bool>("preprocessing.ego_vehicle_mask.enable", true);

    auto x_range_double = this->declare_parameter<std::vector<double>>(
      "preprocessing.ego_vehicle_mask.x_range", std::vector<double>{-1.0, 2.5});
    preproc_params.ego_mask_x_range = std::vector<float>(x_range_double.begin(), x_range_double.end());

    auto y_range_double = this->declare_parameter<std::vector<double>>(
      "preprocessing.ego_vehicle_mask.y_range", std::vector<double>{-1.0, 1.0});
    preproc_params.ego_mask_y_range = std::vector<float>(y_range_double.begin(), y_range_double.end());

    auto z_range_double = this->declare_parameter<std::vector<double>>(
      "preprocessing.ego_vehicle_mask.z_range", std::vector<double>{-2.0, 0.5});
    preproc_params.ego_mask_z_range = std::vector<float>(z_range_double.begin(), z_range_double.end());

    preprocessor_ = std::make_shared<PointCloudPreprocessor>(preproc_params);
    RCLCPP_INFO(this->get_logger(), "Point cloud preprocessing enabled");
  }

  // Initialize ground segmentation
  if (enable_ground_segmentation_) {
    GroundSegmentationParams ground_params;
    ground_params.radial_divider_angle_deg =
      this->declare_parameter<float>("ground_segmentation.radial_divider_angle_deg", 1.0);
    ground_params.global_slope_max_angle_deg =
      this->declare_parameter<float>("ground_segmentation.global_slope_max_angle_deg", 10.0);
    ground_params.local_slope_max_angle_deg =
      this->declare_parameter<float>("ground_segmentation.local_slope_max_angle_deg", 13.0);
    ground_params.non_ground_height_threshold =
      this->declare_parameter<float>("ground_segmentation.non_ground_height_threshold", 0.20);
    ground_params.detection_range_z_max =
      this->declare_parameter<float>("ground_segmentation.detection_range_z_max", 2.5);
    ground_params.grid_size_m =
      this->declare_parameter<float>("ground_segmentation.grid_size_m", 0.1);
    ground_params.min_distance =
      this->declare_parameter<float>("ground_segmentation.min_distance", 0.5);
    ground_params.max_distance =
      this->declare_parameter<float>("ground_segmentation.max_distance", 100.0);

    ground_segmentation_ = std::make_shared<GroundSegmentation>(ground_params);
    RCLCPP_INFO(this->get_logger(), "Ground segmentation enabled");
  }

  // Initialize clustering
  {
    const bool use_height = this->declare_parameter<bool>("clustering.use_height", false);
    const int min_cluster_size = this->declare_parameter<int>("clustering.min_cluster_size", 10);
    const int max_cluster_size = this->declare_parameter<int>("clustering.max_cluster_size", 1000);
    const float tolerance = this->declare_parameter<float>("clustering.tolerance", 0.7);

    if (clustering_method_ == "voxel_grid") {
      const float voxel_leaf_size =
        this->declare_parameter<float>("clustering.voxel_leaf_size", 0.3);
      const int min_points_number_per_voxel =
        this->declare_parameter<int>("clustering.min_points_number_per_voxel", 1);
      const int min_voxel_cluster_size_for_filtering =
        this->declare_parameter<int>("clustering.min_voxel_cluster_size_for_filtering", 65);
      const int max_points_per_voxel_in_large_cluster =
        this->declare_parameter<int>("clustering.max_points_per_voxel_in_large_cluster", 10);
      const int max_voxel_cluster_for_output =
        this->declare_parameter<int>("clustering.max_voxel_cluster_for_output", 800);

      clustering_ = std::make_shared<VoxelGridBasedEuclideanCluster>(
        use_height, min_cluster_size, max_cluster_size, tolerance, voxel_leaf_size,
        min_points_number_per_voxel, min_voxel_cluster_size_for_filtering,
        max_points_per_voxel_in_large_cluster, max_voxel_cluster_for_output);

      RCLCPP_INFO(this->get_logger(), "Using Voxel Grid-based Euclidean Clustering");
    } else {
      clustering_ = std::make_shared<EuclideanCluster>(
        use_height, min_cluster_size, max_cluster_size, tolerance);
      RCLCPP_INFO(this->get_logger(), "Using Standard Euclidean Clustering");
    }
  }

  // Initialize shape estimation
  if (enable_shape_estimation_) {
    ShapeEstimationParams shape_params;
    shape_params.use_corrector = this->declare_parameter<bool>("shape_estimation.use_corrector", false);
    shape_params.use_filter = this->declare_parameter<bool>("shape_estimation.use_filter", false);
    shape_params.min_size = this->declare_parameter<float>("shape_estimation.min_size", 0.3);
    shape_params.max_size = this->declare_parameter<float>("shape_estimation.max_size", 20.0);

    shape_estimator_ = std::make_shared<ShapeEstimator>(shape_params);
    RCLCPP_INFO(this->get_logger(), "Shape estimation enabled");
  }

  // Initialize tracking
  if (enable_tracking_) {
    SimpleTrackerParams tracker_params;
    tracker_params.max_matching_distance =
      this->declare_parameter<float>("tracking.max_matching_distance", 2.0);
    tracker_params.max_invisible_count =
      this->declare_parameter<int>("tracking.max_invisible_count", 3);
    tracker_params.min_visible_count =
      this->declare_parameter<int>("tracking.min_visible_count", 2);
    tracker_params.velocity_smoothing =
      this->declare_parameter<float>("tracking.velocity_smoothing", 0.7);

    tracker_ = std::make_shared<SimpleTracker>(tracker_params);
    RCLCPP_INFO(this->get_logger(), "Tracking enabled");
  }

  // Initialize prediction
  if (enable_prediction_) {
    SimplePredictorParams predictor_params;
    predictor_params.prediction_time_horizon =
      this->declare_parameter<float>("prediction.time_horizon", 5.0);
    predictor_params.prediction_time_step =
      this->declare_parameter<float>("prediction.time_step", 0.5);
    predictor_params.max_prediction_points =
      this->declare_parameter<int>("prediction.max_points", 10);

    predictor_ = std::make_shared<SimplePredictor>(predictor_params);
    RCLCPP_INFO(this->get_logger(), "Prediction enabled");
  }

  // Create subscribers
  using std::placeholders::_1;
  pointcloud_sub_ = this->create_subscription<sensor_msgs::msg::PointCloud2>(
    "input", rclcpp::SensorDataQoS().keep_last(1),
    std::bind(&LidarPerceptionNode::onPointCloud, this, _1));

  // Create publishers
  objects_pub_ = this->create_publisher<lidar_cluster_detection::msg::PredictedObjects>(
    "output/objects", rclcpp::QoS{1});

  // Debug publishers
  if (publish_debug_topics_) {
    filtered_cloud_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
      "debug/filtered_pointcloud", 1);
    non_ground_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
      "debug/non_ground_pointcloud", 1);
    clusters_pub_ = this->create_publisher<lidar_cluster_detection::msg::DetectedObjectsWithFeature>(
      "debug/clusters", 1);
    debug_clusters_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
      "debug/colored_clusters", 1);
    detected_objects_pub_ = this->create_publisher<lidar_cluster_detection::msg::DetectedObjects>(
      "debug/detected_objects", 1);
    tracked_objects_pub_ = this->create_publisher<lidar_cluster_detection::msg::TrackedObjects>(
      "debug/tracked_objects", 1);
  }

  RCLCPP_INFO(this->get_logger(), "Lidar Perception Node initialized (Full Pipeline)");
}

void LidarPerceptionNode::onPointCloud(
  sensor_msgs::msg::PointCloud2::ConstSharedPtr input_msg)
{
  // Check for empty point cloud
  if (input_msg->data.empty() || input_msg->width == 0 || input_msg->height == 0) {
    RCLCPP_DEBUG(get_logger(), "Empty point cloud received, skipping processing");
    return;
  }

  // Step 0: Point cloud preprocessing
  if (enable_preprocessing_ && preprocessor_) {
    sensor_msgs::msg::PointCloud2 filtered_msg;
    preprocessor_->process(input_msg, filtered_msg);

    if (publish_debug_topics_ && filtered_cloud_pub_->get_subscription_count() > 0) {
      filtered_cloud_pub_->publish(filtered_msg);
    }

    input_msg = std::make_shared<sensor_msgs::msg::PointCloud2>(filtered_msg);
    RCLCPP_DEBUG(get_logger(), "Point cloud preprocessing completed");
  }

  // Step 1: Ground segmentation
  sensor_msgs::msg::PointCloud2 non_ground_msg;
  if (enable_ground_segmentation_ && ground_segmentation_) {
    ground_segmentation_->segment(input_msg, non_ground_msg);

    if (publish_debug_topics_ && non_ground_pub_->get_subscription_count() > 0) {
      non_ground_pub_->publish(non_ground_msg);
    }

    RCLCPP_DEBUG(get_logger(), "Ground segmentation completed");
  } else {
    non_ground_msg = *input_msg;
  }

  // Step 2: Clustering
  lidar_cluster_detection::msg::DetectedObjectsWithFeature clusters;
  processClustering(std::make_shared<sensor_msgs::msg::PointCloud2>(non_ground_msg), clusters);

  if (publish_debug_topics_ && clusters_pub_->get_subscription_count() > 0) {
    clusters_pub_->publish(clusters);
  }

  if (publish_debug_topics_ && debug_clusters_pub_->get_subscription_count() > 0) {
    sensor_msgs::msg::PointCloud2 debug_msg;
    convertObjectMsg2SensorMsg(clusters, debug_msg);
    debug_clusters_pub_->publish(debug_msg);
  }

  RCLCPP_DEBUG(get_logger(), "Clustering completed: %zu clusters", clusters.feature_objects.size());

  // Step 3: Shape estimation
  if (enable_shape_estimation_ && shape_estimator_) {
    shape_estimator_->process(clusters);
    RCLCPP_DEBUG(get_logger(), "Shape estimation completed");
  }

  // Step 4: Convert to DetectedObjects
  auto detected_objects = convertToDetectedObjects(clusters);

  if (publish_debug_topics_ && detected_objects_pub_->get_subscription_count() > 0) {
    detected_objects_pub_->publish(detected_objects);
  }

  // Step 5: Tracking
  lidar_cluster_detection::msg::TrackedObjects tracked_objects;
  if (enable_tracking_ && tracker_) {
    tracked_objects = tracker_->track(detected_objects, this->now());
    RCLCPP_DEBUG(get_logger(), "Tracking completed: %zu tracked objects", tracked_objects.objects.size());

    if (publish_debug_topics_ && tracked_objects_pub_->get_subscription_count() > 0) {
      tracked_objects_pub_->publish(tracked_objects);
    }
  } else {
    // If tracking is disabled, create TrackedObjects from DetectedObjects
    tracked_objects.header = detected_objects.header;
    // Note: Without tracking, we don't have velocity or object IDs
  }

  // Step 6: Prediction
  lidar_cluster_detection::msg::PredictedObjects predicted_objects;
  if (enable_prediction_ && predictor_ && enable_tracking_) {
    predicted_objects = predictor_->predict(tracked_objects);
    RCLCPP_DEBUG(get_logger(), "Prediction completed: %zu predicted objects", predicted_objects.objects.size());
  } else {
    // If prediction is disabled, create PredictedObjects from TrackedObjects
    predicted_objects.header = tracked_objects.header;
    for (const auto & tracked_obj : tracked_objects.objects) {
      lidar_cluster_detection::msg::PredictedObject predicted_obj;
      predicted_obj.object_id = tracked_obj.object_id;
      predicted_obj.classification = tracked_obj.classification;
      predicted_obj.kinematics_pose_with_covariance = tracked_obj.kinematics_pose_with_covariance;
      predicted_obj.kinematics_twist_with_covariance = tracked_obj.kinematics_twist_with_covariance;
      predicted_obj.shape = tracked_obj.shape;
      predicted_obj.existence_probability = tracked_obj.existence_probability;
      predicted_objects.objects.push_back(predicted_obj);
    }
  }

  // Step 7: Publish final output
  objects_pub_->publish(predicted_objects);

  RCLCPP_DEBUG(get_logger(), "Published %zu predicted objects", predicted_objects.objects.size());
}

void LidarPerceptionNode::processClustering(
  const sensor_msgs::msg::PointCloud2::ConstSharedPtr & input,
  lidar_cluster_detection::msg::DetectedObjectsWithFeature & clusters)
{
  if (clustering_method_ == "voxel_grid") {
    // Voxel grid method works directly with ROS messages
    clustering_->cluster(input, clusters);
  } else {
    // Standard method uses PCL
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_ptr(new pcl::PointCloud<pcl::PointXYZ>);
    pcl::fromROSMsg(*input, *cloud_ptr);

    std::vector<pcl::PointCloud<pcl::PointXYZ>> cluster_vector;
    clustering_->cluster(cloud_ptr, cluster_vector);

    convertPointCloudClusters2Msg(input->header, cluster_vector, clusters);
  }
}

lidar_cluster_detection::msg::DetectedObjects LidarPerceptionNode::convertToDetectedObjects(
  const lidar_cluster_detection::msg::DetectedObjectsWithFeature & input)
{
  lidar_cluster_detection::msg::DetectedObjects output;
  output.header = input.header;

  for (const auto & feature_object : input.feature_objects) {
    lidar_cluster_detection::msg::DetectedObject object;

    // Copy basic information
    object.existence_probability = 1.0;
    object.classification = feature_object.object.classification;
    object.kinematics_pose_with_covariance = feature_object.object.kinematics_pose_with_covariance;
    object.shape = feature_object.object.shape;

    output.objects.push_back(object);
  }

  return output;
}

}  // namespace lidar_cluster_detection

#include <rclcpp_components/register_node_macro.hpp>

RCLCPP_COMPONENTS_REGISTER_NODE(lidar_cluster_detection::LidarPerceptionNode)
