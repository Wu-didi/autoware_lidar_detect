# 激光雷达检测可视化工具使用指南

## ✨ 功能特性

这个可视化工具参考了Autoware的设计风格，提供以下功能：

### 🎨 可视化内容
- **3D边界框**：显示检测到的物体边界框，颜色根据物体类型区分
- **物体标签**：显示物体类型（CAR, TRUCK, PEDESTRIAN等）和ID
- **速度箭头**：显示运动物体的速度方向和大小
- **预测轨迹**：显示物体的未来运动轨迹预测
- **点云显示**：
  - 原始点云（灰色）
  - 地面分割后的点云（彩色）
  - 聚类后的彩色点云

### 🎨 颜色方案（类似Autoware）
- **绿色** - 汽车 (CAR)
- **青色** - 卡车 (TRUCK)
- **橙色** - 公交车 (BUS)
- **黄色** - 行人 (PEDESTRIAN)
- **紫色** - 自行车 (BICYCLE)
- **深紫色** - 摩托车 (MOTORCYCLE)
- **灰色** - 未知物体 (UNKNOWN)

## 🚀 快速启动

### 方式1：一键启动（推荐）

启动感知系统 + 可视化 + RViz2：

```bash
# Source环境
source install/setup.bash

# 启动完整可视化系统
ros2 launch lidar_cluster_detection visualization.launch.py
```

这会同时启动：
- 感知节点（地面分割+聚类+形状估计+跟踪+预测）
- 可视化节点
- RViz2（自动加载配置）

### 方式2：分开启动

**终端1 - 启动感知节点：**
```bash
source install/setup.bash
ros2 launch lidar_cluster_detection complete_pipeline.launch.py
```

**终端2 - 启动可视化节点：**
```bash
source install/setup.bash
ros2 run lidar_cluster_detection visualization_node \
  --ros-args \
  --remap input/objects:=/perception/object_recognition/objects \
  --remap output/markers:=/visualization/markers
```

**终端3 - 启动RViz2：**
```bash
ros2 run rviz2 rviz2 -d install/lidar_cluster_detection/share/lidar_cluster_detection/rviz/default.rviz
```

## ⚙️ 参数配置

可视化节点支持以下参数：

```bash
ros2 run lidar_cluster_detection visualization_node \
  --ros-args \
  -p show_velocity:=true \        # 显示速度箭头
  -p show_label:=true \            # 显示物体标签
  -p show_id:=true \               # 显示物体ID
  -p show_predicted_path:=true \   # 显示预测轨迹
  -p bbox_line_width:=0.1 \        # 边界框线宽
  -p text_scale:=1.0 \             # 文本大小
  -p velocity_scale:=1.0           # 速度箭头长度缩放
```

## 📊 话题说明

### 订阅的话题
- `/rslidar_points_prev` - 输入点云（sensor_msgs/PointCloud2）
- `/perception/object_recognition/objects` - 检测到的物体（PredictedObjects）

### 发布的话题
- `/visualization/markers` - 可视化标记（MarkerArray）
- `/debug/non_ground_pointcloud` - 地面分割后的点云
- `/debug/colored_clusters` - 彩色聚类点云
- `/debug/detected_objects` - 检测到的物体
- `/debug/tracked_objects` - 跟踪的物体

## 🎮 RViz2 操作

### 常用操作
- **鼠标左键** - 旋转视角
- **鼠标中键** - 平移视角
- **鼠标滚轮** - 缩放视角
- **Shift + 鼠标左键** - 平移视角

### 显示设置
在RViz2左侧的Displays面板中，可以控制：
- ✅ **Input PointCloud** - 显示/隐藏原始点云
- ✅ **Non-Ground Points** - 显示/隐藏地面分割后的点云
- ✅ **Colored Clusters** - 显示/隐藏彩色聚类
- ✅ **Detected Objects** - 显示/隐藏检测物体
  - `bounding_boxes` - 边界框
  - `labels` - 标签
  - `velocities` - 速度箭头
  - `predicted_paths` - 预测轨迹

## 🔧 自定义RViz配置

如果需要修改RViz配置：

1. 启动RViz2并调整显示设置
2. 点击 `File` -> `Save Config As`
3. 保存到: `lidar_cluster_detection/rviz/default.rviz`
4. 重新编译安装：
   ```bash
   colcon build --packages-select lidar_cluster_detection
   source install/setup.bash
   ```

## 🐛 常见问题

### 问题1：RViz2中看不到点云
**解决方案**：
- 检查Fixed Frame是否设置为 `rslidar`
- 确认点云话题是否正确：`/rslidar_points_prev`
- 检查点云是否在发布：`ros2 topic hz /rslidar_points_prev`

### 问题2：看不到边界框
**解决方案**：
- 确认Displays面板中的"Detected Objects"已启用
- 检查marker话题：`ros2 topic echo /visualization/markers`
- 确认感知节点正在运行

### 问题3：边界框位置不对
**解决方案**：
- 检查TF坐标系是否正确
- 确认所有数据都在同一个坐标系（`rslidar`）

### 问题4：预测轨迹不显示
**解决方案**：
- 检查参数 `show_predicted_path` 是否为 true
- 确认物体有速度（静止物体没有轨迹预测）

## 📸 效果预览

启动后你会看到：
- 灰色点云显示激光雷达原始数据
- 彩色聚类显示分割后的物体
- 绿色/青色边界框显示检测到的物体
- 黄色箭头显示物体运动方向
- 渐变线条显示物体未来轨迹预测
- 物体上方显示类型标签和ID

## 🎯 下一步

尝试调整参数以获得最佳可视化效果：
```bash
ros2 launch lidar_cluster_detection visualization.launch.py \
  input_topic:=/your_lidar_topic
```

祝你使用愉快！🎉
