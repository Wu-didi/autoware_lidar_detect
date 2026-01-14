// Copyright 2024 Lidar Cluster Detection
//
// Licensed under the Apache License, Version 2.0 (the "License");

#include "visualization_node.hpp"

#include <cmath>

namespace lidar_cluster_detection
{

VisualizationNode::VisualizationNode(const rclcpp::NodeOptions & options)
: Node("visualization_node", options)
{
  // Declare parameters
  show_velocity_ = this->declare_parameter<bool>("show_velocity", true);
  show_label_ = this->declare_parameter<bool>("show_label", true);
  show_id_ = this->declare_parameter<bool>("show_id", true);
  show_predicted_path_ = this->declare_parameter<bool>("show_predicted_path", true);
  bbox_line_width_ = this->declare_parameter<double>("bbox_line_width", 0.1);
  text_scale_ = this->declare_parameter<double>("text_scale", 1.0);
  velocity_scale_ = this->declare_parameter<double>("velocity_scale", 1.0);

  // Create subscriber
  using std::placeholders::_1;
  predicted_objects_sub_ = this->create_subscription<
    lidar_cluster_detection::msg::PredictedObjects>(
    "input/objects", rclcpp::QoS{1},
    std::bind(&VisualizationNode::onPredictedObjects, this, _1));

  // Create publisher
  markers_pub_ = this->create_publisher<visualization_msgs::msg::MarkerArray>(
    "output/markers", rclcpp::QoS{1});

  RCLCPP_INFO(this->get_logger(), "Visualization Node initialized");
  RCLCPP_INFO(this->get_logger(), "  show_velocity: %s", show_velocity_ ? "true" : "false");
  RCLCPP_INFO(this->get_logger(), "  show_label: %s", show_label_ ? "true" : "false");
  RCLCPP_INFO(this->get_logger(), "  show_predicted_path: %s", show_predicted_path_ ? "true" : "false");
}

void VisualizationNode::onPredictedObjects(
  const lidar_cluster_detection::msg::PredictedObjects::ConstSharedPtr msg)
{
  RCLCPP_INFO(
    this->get_logger(), "Received %zu predicted objects", msg->objects.size());

  auto markers = createPredictedObjectsMarkers(*msg);

  RCLCPP_INFO(
    this->get_logger(), "Publishing %zu markers", markers.markers.size());

  markers_pub_->publish(markers);
}

visualization_msgs::msg::MarkerArray VisualizationNode::createPredictedObjectsMarkers(
  const lidar_cluster_detection::msg::PredictedObjects & objects)
{
  visualization_msgs::msg::MarkerArray marker_array;

  int marker_id = 0;

  for (size_t i = 0; i < objects.objects.size(); ++i) {
    const auto & obj = objects.objects[i];

    // Get color based on classification
    uint8_t label = 0;  // Default to UNKNOWN
    if (!obj.classification.empty()) {
      label = obj.classification[0].label;
    }
    auto color = getColorByClassification(label);

    // Create bounding box
    auto bbox_marker = createBoundingBoxMarker(
      obj.shape, obj.kinematics_pose_with_covariance, objects.header,
      marker_id++, "bounding_boxes", color);
    marker_array.markers.push_back(bbox_marker);

    // Create label text
    if (show_label_ || show_id_) {
      std::string text = "";
      if (show_label_) {
        text = getClassificationName(label);
      }
      if (show_id_) {
        if (!text.empty()) text += "\n";
        text += "ID:" + std::to_string(i);
      }

      auto position = obj.kinematics_pose_with_covariance.pose.position;
      position.z += obj.shape.dimensions.z / 2.0 + 0.5;  // Above the box

      auto text_marker = createTextMarker(
        position, objects.header, marker_id++, "labels", text);
      marker_array.markers.push_back(text_marker);
    }

    // Create velocity arrow
    if (show_velocity_) {
      const auto & velocity = obj.kinematics_twist_with_covariance.twist.linear;
      float speed = std::sqrt(
        velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);

      if (speed > 0.1) {  // Only show if moving
        auto vel_marker = createVelocityMarker(
          obj.kinematics_pose_with_covariance.pose.position,
          velocity, objects.header, marker_id++, "velocities");
        marker_array.markers.push_back(vel_marker);
      }
    }

    // Create predicted path
    if (show_predicted_path_ && !obj.kinematics_predicted_paths.empty()) {
      for (size_t j = 0; j < obj.kinematics_predicted_paths.size(); ++j) {
        auto path_marker = createPathMarker(
          obj.kinematics_predicted_paths[j],
          obj.kinematics_pose_with_covariance.pose.position,
          objects.header, marker_id++, "predicted_paths");
        marker_array.markers.push_back(path_marker);
      }
    }
  }

  return marker_array;
}

visualization_msgs::msg::Marker VisualizationNode::createBoundingBoxMarker(
  const lidar_cluster_detection::msg::Shape & shape,
  const geometry_msgs::msg::PoseWithCovariance & pose_with_cov,
  const std_msgs::msg::Header & header,
  int id,
  const std::string & ns,
  const std_msgs::msg::ColorRGBA & color)
{
  visualization_msgs::msg::Marker marker;
  marker.header = header;
  marker.ns = ns;
  marker.id = id;
  marker.type = visualization_msgs::msg::Marker::CUBE;
  marker.action = visualization_msgs::msg::Marker::ADD;

  marker.pose = pose_with_cov.pose;
  marker.scale.x = shape.dimensions.x > 0.01 ? shape.dimensions.x : 2.0;
  marker.scale.y = shape.dimensions.y > 0.01 ? shape.dimensions.y : 2.0;
  marker.scale.z = shape.dimensions.z > 0.01 ? shape.dimensions.z : 2.0;

  marker.color = color;
  marker.color.a = 0.5;  // More visible

  marker.lifetime = rclcpp::Duration::from_seconds(0.5);

  RCLCPP_DEBUG(
    rclcpp::get_logger("visualization_node"),
    "Creating bbox marker: pos=(%.2f, %.2f, %.2f) size=(%.2f, %.2f, %.2f)",
    marker.pose.position.x, marker.pose.position.y, marker.pose.position.z,
    marker.scale.x, marker.scale.y, marker.scale.z);

  return marker;
}

visualization_msgs::msg::Marker VisualizationNode::createTextMarker(
  const geometry_msgs::msg::Point & position,
  const std_msgs::msg::Header & header,
  int id,
  const std::string & ns,
  const std::string & text)
{
  visualization_msgs::msg::Marker marker;
  marker.header = header;
  marker.ns = ns;
  marker.id = id;
  marker.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
  marker.action = visualization_msgs::msg::Marker::ADD;

  marker.pose.position = position;
  marker.pose.orientation.w = 1.0;

  marker.scale.z = 0.5 * text_scale_;

  marker.color.r = 1.0;
  marker.color.g = 1.0;
  marker.color.b = 1.0;
  marker.color.a = 1.0;

  marker.text = text;
  marker.lifetime = rclcpp::Duration::from_seconds(0.2);

  return marker;
}

visualization_msgs::msg::Marker VisualizationNode::createVelocityMarker(
  const geometry_msgs::msg::Point & position,
  const geometry_msgs::msg::Vector3 & velocity,
  const std_msgs::msg::Header & header,
  int id,
  const std::string & ns)
{
  visualization_msgs::msg::Marker marker;
  marker.header = header;
  marker.ns = ns;
  marker.id = id;
  marker.type = visualization_msgs::msg::Marker::ARROW;
  marker.action = visualization_msgs::msg::Marker::ADD;

  // Start point
  geometry_msgs::msg::Point start = position;
  marker.points.push_back(start);

  // End point (scaled by velocity)
  geometry_msgs::msg::Point end;
  end.x = position.x + velocity.x * velocity_scale_;
  end.y = position.y + velocity.y * velocity_scale_;
  end.z = position.z + velocity.z * velocity_scale_;
  marker.points.push_back(end);

  marker.scale.x = 0.2;  // Arrow shaft diameter
  marker.scale.y = 0.4;  // Arrow head diameter

  marker.color.r = 1.0;
  marker.color.g = 1.0;
  marker.color.b = 0.0;
  marker.color.a = 1.0;

  marker.lifetime = rclcpp::Duration::from_seconds(0.2);

  return marker;
}

visualization_msgs::msg::Marker VisualizationNode::createPathMarker(
  const lidar_cluster_detection::msg::PredictedPath & path,
  const geometry_msgs::msg::Point & start_position,
  const std_msgs::msg::Header & header,
  int id,
  const std::string & ns)
{
  visualization_msgs::msg::Marker marker;
  marker.header = header;
  marker.ns = ns;
  marker.id = id;
  marker.type = visualization_msgs::msg::Marker::LINE_STRIP;
  marker.action = visualization_msgs::msg::Marker::ADD;

  // Add start position
  marker.points.push_back(start_position);

  // Add path points
  for (const auto & pose : path.path) {
    marker.points.push_back(pose.position);
  }

  marker.scale.x = 0.1;  // Line width

  // Color based on confidence (green = high, red = low)
  marker.color.r = 1.0 - path.confidence;
  marker.color.g = path.confidence;
  marker.color.b = 0.0;
  marker.color.a = 0.7;

  marker.lifetime = rclcpp::Duration::from_seconds(0.2);

  return marker;
}

std_msgs::msg::ColorRGBA VisualizationNode::getColorByClassification(uint8_t label)
{
  std_msgs::msg::ColorRGBA color;

  // Colors based on object type (similar to Autoware)
  switch (label) {
    case 0:  // UNKNOWN
      color.r = 0.5; color.g = 0.5; color.b = 0.5; break;
    case 1:  // CAR
      color.r = 0.0; color.g = 1.0; color.b = 0.0; break;
    case 2:  // TRUCK
      color.r = 0.0; color.g = 0.8; color.b = 0.8; break;
    case 3:  // BUS
      color.r = 0.8; color.g = 0.4; color.b = 0.0; break;
    case 4:  // BICYCLE
      color.r = 1.0; color.g = 0.0; color.b = 1.0; break;
    case 5:  // MOTORCYCLE
      color.r = 0.8; color.g = 0.0; color.b = 0.8; break;
    case 6:  // PEDESTRIAN
      color.r = 1.0; color.g = 1.0; color.b = 0.0; break;
    default:
      color.r = 0.5; color.g = 0.5; color.b = 0.5; break;
  }

  color.a = 1.0;
  return color;
}

std::string VisualizationNode::getClassificationName(uint8_t label)
{
  switch (label) {
    case 0: return "UNKNOWN";
    case 1: return "CAR";
    case 2: return "TRUCK";
    case 3: return "BUS";
    case 4: return "BICYCLE";
    case 5: return "MOTORCYCLE";
    case 6: return "PEDESTRIAN";
    default: return "UNKNOWN";
  }
}

}  // namespace lidar_cluster_detection

#include <rclcpp_components/register_node_macro.hpp>
RCLCPP_COMPONENTS_REGISTER_NODE(lidar_cluster_detection::VisualizationNode)
