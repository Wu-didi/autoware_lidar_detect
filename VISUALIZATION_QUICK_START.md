# 激光雷达检测可视化 - 快速使用指南

## 🚀 一键启动（最简单）

```bash
# 1. Source环境
source install/setup.bash

# 2. 启动完整系统（感知 + 可视化 + RViz2）
ros2 launch lidar_cluster_detection visualization.launch.py
```

这会自动启动：
- 感知节点（订阅 `/rslidar_points_prev`）
- 可视化节点
- RViz2（已配置好）

## 📊 查看检测结果

启动后，在RViz2中你会看到：
- **绿色/青色3D方框** - 检测到的物体边界框
- **物体上方的文字** - 显示物体类型和ID
- **黄色箭头** - 物体运动速度和方向
- **彩色线条** - 预测的未来轨迹

### 关键话题说明

| 话题 | 类型 | 说明 |
|------|------|------|
| `/rslidar_points_prev` | sensor_msgs/PointCloud2 | **输入**：激光雷达点云 |
| `/perception/object_recognition/objects` | PredictedObjects | **中间**：检测结果 |
| `/visualization/markers` | MarkerArray | **输出**：可视化标记 |

## 🔧 分步启动（调试用）

如果需要分开启动各个节点进行调试：

### 步骤1：启动感知节点

```bash
source install/setup.bash

ros2 launch lidar_cluster_detection complete_pipeline.launch.py
```

这会订阅 `/rslidar_points_prev` 并发布检测结果到 `/perception/object_recognition/objects`

### 步骤2：启动可视化节点

```bash
source install/setup.bash

ros2 run lidar_cluster_detection visualization_node \
  --ros-args \
  --remap input/objects:=/perception/object_recognition/objects \
  --remap output/markers:=/visualization/markers
```

这会订阅检测结果并发布marker到 `/visualization/markers`

### 步骤3：启动RViz2

```bash
ros2 run rviz2 rviz2 -d install/lidar_cluster_detection/share/lidar_cluster_detection/rviz/default.rviz
```

## 🐛 调试检查

### 1. 检查点云是否在发布

```bash
# 查看点云话题
ros2 topic list | grep lidar

# 查看点云频率
ros2 topic hz /rslidar_points_prev

# 查看点云内容
ros2 topic echo /rslidar_points_prev --once
```

### 2. 检查检测结果是否在发布

```bash
# 查看检测结果频率
ros2 topic hz /perception/object_recognition/objects

# 查看检测到了多少物体
ros2 topic echo /perception/object_recognition/objects
```

### 3. 检查marker是否在发布

```bash
# 查看marker频率
ros2 topic hz /visualization/markers

# 查看marker内容
ros2 topic echo /visualization/markers
```

### 4. 查看节点日志

```bash
# 查看感知节点日志
ros2 node info /lidar_perception_node

# 查看可视化节点日志
ros2 node info /visualization_node
```

## ⚙️ 可视化参数

可以调整以下参数：

```bash
ros2 run lidar_cluster_detection visualization_node \
  --ros-args \
  -p show_velocity:=true \           # 显示速度箭头
  -p show_label:=true \               # 显示物体标签
  -p show_id:=true \                  # 显示物体ID
  -p show_predicted_path:=true \      # 显示预测轨迹
  -p bbox_line_width:=0.1 \           # 边界框线宽
  -p text_scale:=1.0 \                # 文本大小
  -p velocity_scale:=1.0              # 速度箭头长度缩放
```

## 🎨 RViz2 显示设置

在RViz2左侧的Displays面板中：

1. **检查Fixed Frame**
   - 应该设置为 `rslidar`（或你的激光雷达frame）

2. **启用/禁用显示项**
   - ✅ Input PointCloud - 原始点云
   - ✅ Non-Ground Points - 地面分割后
   - ✅ Colored Clusters - 彩色聚类
   - ✅ Detected Objects - 检测结果
     - bounding_boxes - 边界框
     - labels - 标签
     - velocities - 速度
     - predicted_paths - 轨迹

## ❓ 常见问题

### Q: RViz2中看不到任何东西
**A**:
1. 检查Fixed Frame是否正确（应该是 `rslidar`）
2. 确认点云在发布：`ros2 topic hz /rslidar_points_prev`
3. 查看感知节点日志是否有错误

### Q: 看到点云但没有边界框
**A**:
1. 确认检测结果在发布：`ros2 topic echo /perception/object_recognition/objects`
2. 检查是否有检测到物体（可能场景中没有物体）
3. 查看可视化节点日志：可能会显示收到了多少物体

### Q: 边界框位置不对
**A**:
1. 确认坐标系一致（都应该在同一个frame）
2. 检查TF树是否正确

### Q: 如何调整显示效果
**A**:
1. 在RViz2中调整各项的透明度和颜色
2. 修改可视化参数（如 `bbox_line_width`, `text_scale`）
3. 保存RViz配置：`File -> Save Config As`

## 📝 输出示例

当有物体被检测到时，你应该看到类似的输出：

```
[visualization_node]: Received 3 predicted objects
[visualization_node]: Publishing 15 markers
```

这表示检测到3个物体，生成了15个marker（每个物体有多个marker：边界框、标签、速度等）

## 🎯 下一步

- 调整地面分割参数提高检测质量
- 调整聚类参数以适应你的场景
- 自定义RViz配置以获得更好的视觉效果

祝你使用愉快！🎉
