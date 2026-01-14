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

#include "lidar_cluster_detection/simple_tracker.hpp"


#include <algorithm>
#include <cmath>
#include <sstream>

namespace lidar_cluster_detection
{

SimpleTracker::SimpleTracker(const SimpleTrackerParams & params)
: params_(params), next_object_id_(0)
{
}

unique_identifier_msgs::msg::UUID SimpleTracker::generateUUID()
{
  unique_identifier_msgs::msg::UUID uuid;

  // Simple UUID generation using counter
  // In production, use proper UUID generation
  int id = next_object_id_++;

  for (size_t i = 0; i < 16; ++i) {
    uuid.uuid[i] = (id >> (i * 8)) & 0xFF;
  }

  return uuid;
}

std::string SimpleTracker::uuidToString(const unique_identifier_msgs::msg::UUID & uuid)
{
  std::stringstream ss;
  for (size_t i = 0; i < 16; ++i) {
    ss << std::hex << static_cast<int>(uuid.uuid[i]);
  }
  return ss.str();
}

float SimpleTracker::calculateDistance(
  const geometry_msgs::msg::Point & p1,
  const geometry_msgs::msg::Point & p2)
{
  float dx = p1.x - p2.x;
  float dy = p1.y - p2.y;
  float dz = p1.z - p2.z;
  return std::sqrt(dx * dx + dy * dy + dz * dz);
}

void SimpleTracker::associateObjects(
  const lidar_cluster_detection::msg::DetectedObjects & detected_objects,
  std::vector<std::pair<int, std::string>> & associations,
  std::vector<int> & unmatched_detections)
{
  associations.clear();
  unmatched_detections.clear();

  // Simple nearest neighbor association
  std::vector<bool> matched_tracks(tracked_objects_.size(), false);
  std::vector<bool> matched_detections(detected_objects.objects.size(), false);

  // For each detection, find closest track
  for (size_t det_idx = 0; det_idx < detected_objects.objects.size(); ++det_idx) {
    const auto & detection = detected_objects.objects[det_idx];

    float min_distance = params_.max_matching_distance;
    std::string best_track_id;

    for (const auto & [track_id, track] : tracked_objects_) {
      float distance = calculateDistance(
        detection.kinematics_pose_with_covariance.pose.position,
        track.position);

      if (distance < min_distance) {
        min_distance = distance;
        best_track_id = track_id;
      }
    }

    if (!best_track_id.empty()) {
      associations.push_back({det_idx, best_track_id});
      matched_detections[det_idx] = true;
    }
  }

  // Find unmatched detections
  for (size_t i = 0; i < matched_detections.size(); ++i) {
    if (!matched_detections[i]) {
      unmatched_detections.push_back(i);
    }
  }
}

void SimpleTracker::updateTrackedObject(
  TrackedObjectState & tracked_obj,
  const lidar_cluster_detection::msg::DetectedObject & detected_obj,
  const rclcpp::Time & current_time)
{
  // Update position
  tracked_obj.prev_position = tracked_obj.position;
  tracked_obj.position = detected_obj.kinematics_pose_with_covariance.pose.position;

  // Calculate velocity
  double dt = (current_time - tracked_obj.last_update_time).seconds();
  if (dt > 0.001) {  // Avoid division by zero
    geometry_msgs::msg::Vector3 new_velocity;
    new_velocity.x = (tracked_obj.position.x - tracked_obj.prev_position.x) / dt;
    new_velocity.y = (tracked_obj.position.y - tracked_obj.prev_position.y) / dt;
    new_velocity.z = (tracked_obj.position.z - tracked_obj.prev_position.z) / dt;

    // Smooth velocity
    tracked_obj.velocity.x = params_.velocity_smoothing * tracked_obj.velocity.x +
                             (1.0 - params_.velocity_smoothing) * new_velocity.x;
    tracked_obj.velocity.y = params_.velocity_smoothing * tracked_obj.velocity.y +
                             (1.0 - params_.velocity_smoothing) * new_velocity.y;
    tracked_obj.velocity.z = params_.velocity_smoothing * tracked_obj.velocity.z +
                             (1.0 - params_.velocity_smoothing) * new_velocity.z;
  }

  // Update classification
  if (!detected_obj.classification.empty()) {
    tracked_obj.classification = detected_obj.classification[0].label;
  }

  // Update counters
  tracked_obj.consecutive_invisible_count = 0;
  tracked_obj.consecutive_visible_count++;
  tracked_obj.last_update_time = current_time;
}

TrackedObjectState SimpleTracker::createTrackedObject(
  const lidar_cluster_detection::msg::DetectedObject & detected_obj,
  const rclcpp::Time & current_time)
{
  TrackedObjectState tracked_obj;
  tracked_obj.uuid = generateUUID();
  tracked_obj.position = detected_obj.kinematics_pose_with_covariance.pose.position;
  tracked_obj.prev_position = tracked_obj.position;
  tracked_obj.velocity.x = 0.0;
  tracked_obj.velocity.y = 0.0;
  tracked_obj.velocity.z = 0.0;
  tracked_obj.last_update_time = current_time;
  tracked_obj.consecutive_invisible_count = 0;
  tracked_obj.consecutive_visible_count = 1;

  if (!detected_obj.classification.empty()) {
    tracked_obj.classification = detected_obj.classification[0].label;
  } else {
    tracked_obj.classification = lidar_cluster_detection::msg::ObjectClassification::UNKNOWN;
  }

  return tracked_obj;
}

void SimpleTracker::removeOldTracks()
{
  auto it = tracked_objects_.begin();
  while (it != tracked_objects_.end()) {
    if (it->second.consecutive_invisible_count > params_.max_invisible_count) {
      it = tracked_objects_.erase(it);
    } else {
      ++it;
    }
  }
}

lidar_cluster_detection::msg::TrackedObjects SimpleTracker::track(
  const lidar_cluster_detection::msg::DetectedObjects & detected_objects,
  const rclcpp::Time & current_time)
{
  lidar_cluster_detection::msg::TrackedObjects tracked_objects_msg;
  tracked_objects_msg.header = detected_objects.header;

  // Associate detections with tracks
  std::vector<std::pair<int, std::string>> associations;
  std::vector<int> unmatched_detections;
  associateObjects(detected_objects, associations, unmatched_detections);

  // Update matched tracks
  for (const auto & [det_idx, track_id] : associations) {
    updateTrackedObject(
      tracked_objects_[track_id],
      detected_objects.objects[det_idx],
      current_time);
  }

  // Create new tracks for unmatched detections
  for (int det_idx : unmatched_detections) {
    auto new_track = createTrackedObject(detected_objects.objects[det_idx], current_time);
    std::string track_id = uuidToString(new_track.uuid);
    tracked_objects_[track_id] = new_track;
  }

  // Increment invisible count for unmatched tracks
  for (auto & [track_id, track] : tracked_objects_) {
    bool matched = false;
    for (const auto & [det_idx, matched_track_id] : associations) {
      if (matched_track_id == track_id) {
        matched = true;
        break;
      }
    }
    if (!matched) {
      track.consecutive_invisible_count++;
    }
  }

  // Remove old tracks
  removeOldTracks();

  // Convert to output message
  for (const auto & [track_id, track] : tracked_objects_) {
    // Only output confirmed tracks
    if (track.consecutive_visible_count >= params_.min_visible_count) {
      lidar_cluster_detection::msg::TrackedObject tracked_obj;

      // Set UUID
      tracked_obj.object_id = track.uuid;

      // Set classification
      lidar_cluster_detection::msg::ObjectClassification classification;
      classification.label = track.classification;
      classification.probability = 0.8;
      tracked_obj.classification.push_back(classification);

      // Set kinematics
      tracked_obj.kinematics_pose_with_covariance.pose.position = track.position;
      tracked_obj.kinematics_pose_with_covariance.pose.orientation.w = 1.0;

      // Set velocity
      tracked_obj.kinematics_twist_with_covariance.twist.linear = track.velocity;

      // Set existence probability
      tracked_obj.existence_probability = 0.9;

      // Find corresponding detected object for shape
      for (const auto & [det_idx, matched_track_id] : associations) {
        if (matched_track_id == track_id) {
          tracked_obj.shape = detected_objects.objects[det_idx].shape;
          tracked_obj.kinematics_pose_with_covariance.pose.orientation =
            detected_objects.objects[det_idx].kinematics_pose_with_covariance.pose.orientation;
          break;
        }
      }

      tracked_objects_msg.objects.push_back(tracked_obj);
    }
  }

  return tracked_objects_msg;
}

}  // namespace lidar_cluster_detection
