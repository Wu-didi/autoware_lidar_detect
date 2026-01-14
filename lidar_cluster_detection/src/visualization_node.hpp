// Copyright 2024 Lidar Cluster Detection
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.

#pragma once

#include <lidar_cluster_detection/msg/predicted_objects.hpp>
#include <rclcpp/rclcpp.hpp>
#include <visualization_msgs/msg/marker_array.hpp>

#include <memory>
#include <string>

namespace lidar_cluster_detection
{

class VisualizationNode : public rclcpp::Node
{
public:
  explicit VisualizationNode(const rclcpp::NodeOptions & options);

private:
  void onPredictedObjects(
    const lidar_cluster_detection::msg::PredictedObjects::ConstSharedPtr msg);

  visualization_msgs::msg::MarkerArray createPredictedObjectsMarkers(
    const lidar_cluster_detection::msg::PredictedObjects & objects);

  visualization_msgs::msg::Marker createBoundingBoxMarker(
    const lidar_cluster_detection::msg::Shape & shape,
    const geometry_msgs::msg::PoseWithCovariance & pose_with_cov,
    const std_msgs::msg::Header & header,
    int id,
    const std::string & ns,
    const std_msgs::msg::ColorRGBA & color);

  visualization_msgs::msg::Marker createTextMarker(
    const geometry_msgs::msg::Point & position,
    const std_msgs::msg::Header & header,
    int id,
    const std::string & ns,
    const std::string & text);

  visualization_msgs::msg::Marker createVelocityMarker(
    const geometry_msgs::msg::Point & position,
    const geometry_msgs::msg::Vector3 & velocity,
    const std_msgs::msg::Header & header,
    int id,
    const std::string & ns);

  visualization_msgs::msg::Marker createPathMarker(
    const lidar_cluster_detection::msg::PredictedPath & path,
    const geometry_msgs::msg::Point & start_position,
    const std_msgs::msg::Header & header,
    int id,
    const std::string & ns);

  std_msgs::msg::ColorRGBA getColorByClassification(uint8_t label);
  std::string getClassificationName(uint8_t label);

  rclcpp::Subscription<lidar_cluster_detection::msg::PredictedObjects>::SharedPtr
    predicted_objects_sub_;
  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr markers_pub_;

  bool show_velocity_;
  bool show_label_;
  bool show_id_;
  bool show_predicted_path_;
  double bbox_line_width_;
  double text_scale_;
  double velocity_scale_;
};

}  // namespace lidar_cluster_detection
