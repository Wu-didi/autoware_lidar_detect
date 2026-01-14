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

#include <lidar_cluster_detection/msg/detected_objects.hpp>
#include <lidar_cluster_detection/msg/tracked_objects.hpp>
#include <geometry_msgs/msg/point.hpp>
#include <geometry_msgs/msg/vector3.hpp>
#include <rclcpp/rclcpp.hpp>
#include <unique_identifier_msgs/msg/uuid.hpp>

#include <map>
#include <memory>
#include <vector>

namespace lidar_cluster_detection
{

struct TrackedObjectState
{
  unique_identifier_msgs::msg::UUID uuid;
  geometry_msgs::msg::Point position;
  geometry_msgs::msg::Point prev_position;
  geometry_msgs::msg::Vector3 velocity;
  rclcpp::Time last_update_time;
  int consecutive_invisible_count;
  int consecutive_visible_count;
  uint8_t classification;
};

struct SimpleTrackerParams
{
  float max_matching_distance = 2.0;  // Maximum distance for object association (m)
  float min_iou = 0.1;                 // Minimum IoU for matching
  int max_invisible_count = 3;         // Maximum frames an object can be invisible
  int min_visible_count = 2;           // Minimum frames to confirm a track
  float velocity_smoothing = 0.7;      // Velocity smoothing factor (0-1)
};

class SimpleTracker
{
public:
  explicit SimpleTracker(const SimpleTrackerParams & params);
  ~SimpleTracker() = default;

  // Process detected objects and output tracked objects
  lidar_cluster_detection::msg::TrackedObjects track(
    const lidar_cluster_detection::msg::DetectedObjects & detected_objects,
    const rclcpp::Time & current_time);

private:
  SimpleTrackerParams params_;
  std::map<std::string, TrackedObjectState> tracked_objects_;
  int next_object_id_;

  // Generate unique UUID
  unique_identifier_msgs::msg::UUID generateUUID();

  // Convert UUID to string for map key
  std::string uuidToString(const unique_identifier_msgs::msg::UUID & uuid);

  // Associate detected objects with tracked objects
  void associateObjects(
    const lidar_cluster_detection::msg::DetectedObjects & detected_objects,
    std::vector<std::pair<int, std::string>> & associations,
    std::vector<int> & unmatched_detections);

  // Calculate distance between two positions
  float calculateDistance(
    const geometry_msgs::msg::Point & p1,
    const geometry_msgs::msg::Point & p2);

  // Update tracked object with new detection
  void updateTrackedObject(
    TrackedObjectState & tracked_obj,
    const lidar_cluster_detection::msg::DetectedObject & detected_obj,
    const rclcpp::Time & current_time);

  // Create new tracked object from detection
  TrackedObjectState createTrackedObject(
    const lidar_cluster_detection::msg::DetectedObject & detected_obj,
    const rclcpp::Time & current_time);

  // Remove old tracks
  void removeOldTracks();
};

}  // namespace lidar_cluster_detection
