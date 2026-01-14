#!/bin/bash

# 激光雷达聚类检测 - 快速测试脚本

echo "=========================================="
echo "  Lidar Cluster Detection - Quick Test"
echo "=========================================="
echo ""

# 检查是否已经编译
if [ ! -d "install/lidar_cluster_detection" ]; then
    echo "Package not built. Building now..."
    colcon build --packages-select lidar_cluster_detection
    if [ $? -ne 0 ]; then
        echo "Build failed! Please check the error messages above."
        exit 1
    fi
fi

# Source the workspace
source install/setup.bash

echo ""
echo "Select clustering method:"
echo "1) Standard Euclidean Clustering (accurate, moderate speed)"
echo "2) Voxel Grid-based Clustering (fast, 10-100x speedup)"
echo ""
read -p "Enter choice [1-2]: " choice

case $choice in
    1)
        METHOD="standard"
        echo "Using Standard Euclidean Clustering"
        ;;
    2)
        METHOD="voxel_grid"
        echo "Using Voxel Grid-based Clustering"
        ;;
    *)
        echo "Invalid choice. Using standard method."
        METHOD="standard"
        ;;
esac

echo ""
read -p "Enter input point cloud topic [/lidar/points]: " INPUT_TOPIC
INPUT_TOPIC=${INPUT_TOPIC:-/lidar/points}

read -p "Enter output topic [/detection/clusters]: " OUTPUT_TOPIC
OUTPUT_TOPIC=${OUTPUT_TOPIC:-/detection/clusters}

echo ""
echo "=========================================="
echo "Starting cluster detection node..."
echo "Method: $METHOD"
echo "Input: $INPUT_TOPIC"
echo "Output: $OUTPUT_TOPIC"
echo "Debug visualization: ${OUTPUT_TOPIC}/debug/clusters"
echo "=========================================="
echo ""
echo "Press Ctrl+C to stop"
echo ""

ros2 launch lidar_cluster_detection cluster_detection.launch.py \
    clustering_method:=$METHOD \
    input_topic:=$INPUT_TOPIC \
    output_topic:=$OUTPUT_TOPIC
