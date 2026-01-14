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

#include "lidar_cluster_detection/simple_predictor.hpp"

#include <cmath>

namespace lidar_cluster_detection
{

SimplePredictor::SimplePredictor(const SimplePredictorParams & params)
: params_(params)
{
}

lidar_cluster_detection::msg::PredictedPath SimplePredictor::predictConstantVelocity(
  const lidar_cluster_detection::msg::TrackedObject & tracked_obj)
{
  lidar_cluster_detection::msg::PredictedPath predicted_path;

  const auto & current_pose = tracked_obj.kinematics_pose_with_covariance.pose;
  const auto & velocity = tracked_obj.kinematics_twist_with_covariance.twist.linear;

  // Calculate velocity magnitude
  float speed = std::sqrt(
    velocity.x * velocity.x +
    velocity.y * velocity.y +
    velocity.z * velocity.z);

  // Generate prediction points
  int num_points = std::min(
    params_.max_prediction_points,
    static_cast<int>(params_.prediction_time_horizon / params_.prediction_time_step));

  for (int i = 0; i <= num_points; ++i) {
    float t = i * params_.prediction_time_step;

    geometry_msgs::msg::Pose predicted_pose;
    predicted_pose.position.x = current_pose.position.x + velocity.x * t;
    predicted_pose.position.y = current_pose.position.y + velocity.y * t;
    predicted_pose.position.z = current_pose.position.z + velocity.z * t;
    predicted_pose.orientation = current_pose.orientation;

    predicted_path.path.push_back(predicted_pose);
  }

  // Set confidence based on speed (higher speed = lower confidence)
  if (speed < 0.5) {
    predicted_path.confidence = 0.9;  // Static or slow moving
  } else if (speed < 5.0) {
    predicted_path.confidence = 0.7;  // Normal speed
  } else {
    predicted_path.confidence = 0.5;  // High speed
  }

  predicted_path.time_step = rclcpp::Duration::from_seconds(params_.prediction_time_step);

  return predicted_path;
}

lidar_cluster_detection::msg::PredictedPath SimplePredictor::predictStatic(
  const lidar_cluster_detection::msg::TrackedObject & tracked_obj)
{
  lidar_cluster_detection::msg::PredictedPath predicted_path;

  const auto & current_pose = tracked_obj.kinematics_pose_with_covariance.pose;

  // For static objects, predict same position
  int num_points = std::min(
    params_.max_prediction_points,
    static_cast<int>(params_.prediction_time_horizon / params_.prediction_time_step));

  for (int i = 0; i <= num_points; ++i) {
    predicted_path.path.push_back(current_pose);
  }

  predicted_path.confidence = 0.95;  // High confidence for static objects
  predicted_path.time_step = rclcpp::Duration::from_seconds(params_.prediction_time_step);

  return predicted_path;
}

lidar_cluster_detection::msg::PredictedObjects SimplePredictor::predict(
  const lidar_cluster_detection::msg::TrackedObjects & tracked_objects)
{
  lidar_cluster_detection::msg::PredictedObjects predicted_objects;
  predicted_objects.header = tracked_objects.header;

  for (const auto & tracked_obj : tracked_objects.objects) {
    lidar_cluster_detection::msg::PredictedObject predicted_obj;

    // Copy basic information
    predicted_obj.object_id = tracked_obj.object_id;
    predicted_obj.classification = tracked_obj.classification;
    predicted_obj.kinematics_pose_with_covariance = tracked_obj.kinematics_pose_with_covariance;
    predicted_obj.kinematics_twist_with_covariance = tracked_obj.kinematics_twist_with_covariance;
    predicted_obj.shape = tracked_obj.shape;
    predicted_obj.existence_probability = tracked_obj.existence_probability;

    // Calculate velocity magnitude
    const auto & velocity = tracked_obj.kinematics_twist_with_covariance.twist.linear;
    float speed = std::sqrt(
      velocity.x * velocity.x +
      velocity.y * velocity.y +
      velocity.z * velocity.z);

    // Predict trajectory based on velocity
    if (speed < 0.1) {
      // Static object
      predicted_obj.kinematics_predicted_paths.push_back(predictStatic(tracked_obj));
    } else {
      // Moving object - use constant velocity model
      predicted_obj.kinematics_predicted_paths.push_back(predictConstantVelocity(tracked_obj));
    }

    predicted_objects.objects.push_back(predicted_obj);
  }

  return predicted_objects;
}

}  // namespace lidar_cluster_detection
