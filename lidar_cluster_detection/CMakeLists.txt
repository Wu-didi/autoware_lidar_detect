cmake_minimum_required(VERSION 3.14)
project(lidar_cluster_detection)

# Default to C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find dependencies
find_package(ament_cmake_auto REQUIRED)
find_package(rosidl_default_generators REQUIRED)
ament_auto_find_build_dependencies()

find_package(PCL REQUIRED)

# Generate custom messages
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/ObjectClassification.msg"
  "msg/Shape.msg"
  "msg/DetectedObject.msg"
  "msg/DetectedObjects.msg"
  "msg/DetectedObjectWithFeature.msg"
  "msg/DetectedObjectsWithFeature.msg"
  "msg/TrackedObject.msg"
  "msg/TrackedObjects.msg"
  "msg/PredictedPath.msg"
  "msg/PredictedObject.msg"
  "msg/PredictedObjects.msg"
  DEPENDENCIES
    builtin_interfaces
    geometry_msgs
    sensor_msgs
    std_msgs
    unique_identifier_msgs
)

include_directories(
  include
  SYSTEM
  ${PCL_COMMON_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
)

# Build clustering library
ament_auto_add_library(${PROJECT_NAME}_lib SHARED
  src/euclidean_cluster.cpp
  src/voxel_grid_based_euclidean_cluster.cpp
  src/utils.cpp
  src/ground_segmentation.cpp
  src/shape_estimator.cpp
  src/simple_tracker.cpp
  src/simple_predictor.cpp
  src/pointcloud_preprocessor.cpp
)

target_link_libraries(${PROJECT_NAME}_lib
  ${PCL_LIBRARIES}
)

target_include_directories(${PROJECT_NAME}_lib
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Build node
ament_auto_add_library(${PROJECT_NAME}_node_core SHARED
  src/cluster_detection_node.cpp
)

target_link_libraries(${PROJECT_NAME}_node_core
  ${PCL_LIBRARIES}
  ${PROJECT_NAME}_lib
)

rclcpp_components_register_node(${PROJECT_NAME}_node_core
  PLUGIN "lidar_cluster_detection::ClusterDetectionNode"
  EXECUTABLE cluster_detection_node
)

# Build unified perception node
ament_auto_add_library(${PROJECT_NAME}_perception_node_core SHARED
  src/lidar_perception_node.cpp
)

target_link_libraries(${PROJECT_NAME}_perception_node_core
  ${PCL_LIBRARIES}
  ${PROJECT_NAME}_lib
)

rclcpp_components_register_node(${PROJECT_NAME}_perception_node_core
  PLUGIN "lidar_cluster_detection::LidarPerceptionNode"
  EXECUTABLE lidar_perception_node
)

# Build visualization node
ament_auto_add_library(${PROJECT_NAME}_visualization_node_core SHARED
  src/visualization_node.cpp
)

target_link_libraries(${PROJECT_NAME}_visualization_node_core
  ${PROJECT_NAME}_lib
)

rclcpp_components_register_node(${PROJECT_NAME}_visualization_node_core
  PLUGIN "lidar_cluster_detection::VisualizationNode"
  EXECUTABLE visualization_node
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

# Make sure our messages are built before our libraries/nodes
rosidl_target_interfaces(${PROJECT_NAME}_lib ${PROJECT_NAME} "rosidl_typesupport_cpp")
rosidl_target_interfaces(${PROJECT_NAME}_node_core ${PROJECT_NAME} "rosidl_typesupport_cpp")
rosidl_target_interfaces(${PROJECT_NAME}_perception_node_core ${PROJECT_NAME} "rosidl_typesupport_cpp")
rosidl_target_interfaces(${PROJECT_NAME}_visualization_node_core ${PROJECT_NAME} "rosidl_typesupport_cpp")

ament_auto_package(INSTALL_TO_SHARE
  launch
  config
  rviz
)
