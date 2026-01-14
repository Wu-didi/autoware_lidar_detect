#!/bin/bash
# 快速测试可视化功能

echo "===== 激光雷达检测可视化测试 ====="
echo ""

# Source环境
echo "1. Sourcing environment..."
source install/setup.bash

echo ""
echo "=== 话题检查 ==="
echo "检查关键话题..."

# 检查点云话题
echo "检查点云话题 /rslidar_points_prev:"
timeout 2s ros2 topic hz /rslidar_points_prev 2>&1 || echo "  ❌ 点云话题没有数据"

# 检查检测结果话题
echo ""
echo "检查检测结果话题..."
ros2 topic list | grep -E "perception|objects|markers" || echo "  未找到相关话题"

# 检查节点状态
echo ""
echo "=== 检查运行的节点 ==="
ros2 node list | grep -E "lidar|visual"

echo ""
echo "✅ 如果看到以下话题，说明系统运行正常："
echo "   - /rslidar_points_prev (点云输入)"
echo "   - /perception/object_recognition/objects (检测结果)"
echo "   - /visualization/markers (可视化标记)"
echo ""
echo "📊 使用以下命令查看数据："
echo "   ros2 topic hz /rslidar_points_prev"
echo "   ros2 topic hz /perception/object_recognition/objects"
echo "   ros2 topic hz /visualization/markers"
