#!/bin/bash

echo "================================"
echo "可视化诊断工具"
echo "================================"
echo ""

echo "1️⃣  检查节点运行状态..."
echo "--------------------------------"
ros2 node list | grep -E "lidar_perception_node|visualization_node" || echo "❌ 节点未运行！"
echo ""

echo "2️⃣  检查Topic发布状态..."
echo "--------------------------------"

echo "检查输入点云 /rslidar_points_prev:"
timeout 2 ros2 topic hz /rslidar_points_prev 2>/dev/null || echo "❌ 没有点云数据！"
echo ""

echo "检查检测结果 /perception/object_recognition/objects:"
timeout 2 ros2 topic hz /perception/object_recognition/objects 2>/dev/null || echo "❌ 没有检测结果！"
echo ""

echo "检查可视化markers /visualization/markers:"
timeout 2 ros2 topic hz /visualization/markers 2>/dev/null || echo "❌ 没有marker数据！"
echo ""

echo "3️⃣  检查检测到的物体数量..."
echo "--------------------------------"
echo "获取最新一帧的检测结果..."
OBJECTS_OUTPUT=$(timeout 3 ros2 topic echo /perception/object_recognition/objects --once 2>/dev/null)
if [ $? -eq 0 ]; then
    OBJECT_COUNT=$(echo "$OBJECTS_OUTPUT" | grep -c "object_id:")
    echo "✅ 检测到 $OBJECT_COUNT 个物体"
    if [ "$OBJECT_COUNT" -eq 0 ]; then
        echo "⚠️  场景中没有检测到物体！"
    fi
else
    echo "❌ 无法获取检测结果"
fi
echo ""

echo "4️⃣  检查Marker发布情况..."
echo "--------------------------------"
echo "获取最新一帧的marker..."
MARKER_OUTPUT=$(timeout 3 ros2 topic echo /visualization/markers --once 2>/dev/null)
if [ $? -eq 0 ]; then
    MARKER_COUNT=$(echo "$MARKER_OUTPUT" | grep -c "id:")
    echo "✅ 发布了 $MARKER_COUNT 个markers"
    if [ "$MARKER_COUNT" -eq 0 ]; then
        echo "⚠️  没有marker被发布！"
    fi
else
    echo "❌ 无法获取marker数据"
fi
echo ""

echo "5️⃣  检查TF坐标系..."
echo "--------------------------------"
timeout 2 ros2 run tf2_ros tf2_echo rslidar base_link 2>/dev/null || echo "⚠️  无法检查TF，可能TF树不完整"
echo ""

echo "================================"
echo "诊断建议:"
echo "================================"

# 给出具体建议
if ! ros2 topic hz /rslidar_points_prev &>/dev/null; then
    echo "❌ 问题：没有输入点云数据"
    echo "   解决：请先启动点云源（rosbag或雷达驱动）"
    echo "   命令示例：ros2 bag play your_bag.db3"
elif ! ros2 topic hz /perception/object_recognition/objects &>/dev/null; then
    echo "❌ 问题：感知节点没有输出"
    echo "   解决：检查感知节点日志"
    echo "   命令：ros2 node info /lidar_perception_node"
elif ! ros2 topic hz /visualization/markers &>/dev/null; then
    echo "❌ 问题：可视化节点没有输出"
    echo "   解决：检查可视化节点日志"
    echo "   命令：ros2 node info /visualization_node"
else
    echo "✅ 所有topic都在正常发布"
    echo "   如果RViz中仍看不到，请检查："
    echo "   1. RViz的Fixed Frame是否设置为 'rslidar'"
    echo "   2. MarkerArray显示项是否启用"
    echo "   3. Topic名称是否为 '/visualization/markers'"
fi

echo ""
echo "================================"
