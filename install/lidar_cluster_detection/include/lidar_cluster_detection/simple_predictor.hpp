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

#include <lidar_cluster_detection/msg/predicted_objects.hpp>
#include <lidar_cluster_detection/msg/tracked_objects.hpp>
#include <rclcpp/rclcpp.hpp>

#include <memory>

namespace lidar_cluster_detection
{

struct SimplePredictorParams
{
  float prediction_time_horizon = 5.0;  // Prediction time horizon (seconds)
  float prediction_time_step = 0.5;     // Time step for prediction (seconds)
  int max_prediction_points = 10;       // Maximum number of prediction points
};

class SimplePredictor
{
public:
  explicit SimplePredictor(const SimplePredictorParams & params);
  ~SimplePredictor() = default;

  // Predict future trajectories for tracked objects
  lidar_cluster_detection::msg::PredictedObjects predict(
    const lidar_cluster_detection::msg::TrackedObjects & tracked_objects);

private:
  SimplePredictorParams params_;

  // Predict trajectory using constant velocity model
  lidar_cluster_detection::msg::PredictedPath predictConstantVelocity(
    const lidar_cluster_detection::msg::TrackedObject & tracked_obj);

  // Predict trajectory for static objects
  lidar_cluster_detection::msg::PredictedPath predictStatic(
    const lidar_cluster_detection::msg::TrackedObject & tracked_obj);
};

}  // namespace lidar_cluster_detection
