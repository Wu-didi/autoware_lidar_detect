# Lidar Cluster Detection

完整的激光雷达感知系统，从原始点云到障碍物信息的端到端解决方案。

## 🎯 两种使用模式

### 模式 1: 完整感知流程（推荐用于生产）⭐
```
原始点云 → 地面分割 → 聚类 → 形状估计 → 障碍物信息（给Planner）
```
- 使用节点: `lidar_perception_node`
- 输出格式: `autoware_perception_msgs/DetectedObjects`
- 包含: 位置、姿态、边界框、分类
- 详见: [FULL_PERCEPTION_GUIDE.md](FULL_PERCEPTION_GUIDE.md)

### 模式 2: 仅聚类检测（用于开发调试）
```
点云 → 聚类 → 聚类结果
```
- 使用节点: `cluster_detection_node`
- 输出格式: `tier4_perception_msgs/DetectedObjectsWithFeature`

---

## 功能特性

### 完整感知流程（新增）⭐
- **地面分割**: 基于射线的地面检测，自动移除地面点
- **欧几里得聚类**: 分组障碍物点云
- **形状估计**: PCA 边界框计算，自动估计尺寸和姿态
- **物体分类**: 基于尺寸的简单分类（行人/车辆/卡车）
- **标准输出**: 兼容 Autoware 的 DetectedObjects 格式

### 双聚类算法支持
- **标准欧几里得聚类**: 基于 PCL 的稳定实现，适合中等规模点云
- **体素网格加速聚类**: 性能提升 10-100 倍，适合大规模点云和实时应用

### 灵活配置
- 2D/3D 聚类切换
- 可调节的聚类参数（距离阈值、最小/最大簇大小等）
- 运行时算法切换
- 模块化设计，每个模块可独立开关

## 目录结构

```
lidar_cluster_detection/
├── include/lidar_cluster_detection/
│   ├── euclidean_cluster_interface.hpp  # 聚类接口基类
│   ├── euclidean_cluster.hpp            # 标准欧几里得聚类
│   ├── voxel_grid_based_euclidean_cluster.hpp  # 体素网格聚类
│   ├── ground_segmentation.hpp          # 地面分割 ⭐
│   ├── shape_estimator.hpp              # 形状估计 ⭐
│   └── utils.hpp                        # 工具函数
├── src/
│   ├── euclidean_cluster.cpp
│   ├── voxel_grid_based_euclidean_cluster.cpp
│   ├── utils.cpp
│   ├── ground_segmentation.cpp          # 地面分割实现 ⭐
│   ├── shape_estimator.cpp              # 形状估计实现 ⭐
│   ├── cluster_detection_node.cpp       # 聚类节点（模式2）
│   ├── lidar_perception_node.hpp        # 完整感知节点头文件 ⭐
│   └── lidar_perception_node.cpp        # 完整感知节点实现 ⭐
├── config/
│   ├── standard_clustering.param.yaml   # 标准聚类配置
│   ├── voxel_grid_clustering.param.yaml # 体素网格聚类配置
│   ├── full_perception_standard.param.yaml   # 完整流程配置 ⭐
│   └── full_perception_voxel_grid.param.yaml # 完整流程配置（加速）⭐
├── launch/
│   ├── cluster_detection.launch.py      # 聚类启动文件（模式2）
│   └── full_perception.launch.py        # 完整感知启动文件（模式1）⭐
├── CMakeLists.txt
├── package.xml
├── README.md                            # 本文档
├── BUILD_INSTRUCTIONS.md                # 编译说明
├── PROJECT_SUMMARY.md                   # 项目总结
└── FULL_PERCEPTION_GUIDE.md            # 完整感知流程指南 ⭐
```

## 依赖项

- ROS2 (Humble/Foxy)
- PCL (Point Cloud Library)
- autoware_perception_msgs
- tier4_perception_msgs
- sensor_msgs
- geometry_msgs

## 编译

```bash
cd /home/wudi/autoware_lidar_detect
colcon build --packages-select lidar_cluster_detection
source install/setup.bash
```

## 使用方法

### 1. 使用标准欧几里得聚类

```bash
ros2 launch lidar_cluster_detection cluster_detection.launch.py \
  clustering_method:=standard \
  input_topic:=/lidar/points \
  output_topic:=/detection/clusters
```

### 2. 使用体素网格加速聚类

```bash
ros2 launch lidar_cluster_detection cluster_detection.launch.py \
  clustering_method:=voxel_grid \
  input_topic:=/lidar/points \
  output_topic:=/detection/clusters
```

### 3. 直接运行节点

```bash
ros2 run lidar_cluster_detection cluster_detection_node \
  --ros-args \
  --params-file config/standard_clustering.param.yaml \
  -r input:=/lidar/points \
  -r output:=/detection/clusters
```

## 话题接口

### 订阅话题

- `input` (`sensor_msgs/PointCloud2`)
  - 输入点云数据

### 发布话题

- `output` (`tier4_perception_msgs/DetectedObjectsWithFeature`)
  - 检测到的对象，包含聚类点云和质心位置

- `debug/clusters` (`sensor_msgs/PointCloud2`)
  - 彩色可视化的聚类结果（仅在有订阅者时发布）

## 参数说明

### 通用参数

| 参数名 | 类型 | 默认值 | 说明 |
|--------|------|--------|------|
| `clustering_method` | string | "standard" | 聚类方法："standard" 或 "voxel_grid" |
| `use_height` | bool | false | 是否使用 3D 聚类（false 为 2D） |
| `min_cluster_size` | int | 10 | 最小簇点数 |
| `max_cluster_size` | int | 1000 | 最大簇点数 |
| `tolerance` | float | 0.7 | 聚类距离阈值（米） |

### 体素网格特定参数

| 参数名 | 类型 | 默认值 | 说明 |
|--------|------|--------|------|
| `voxel_leaf_size` | float | 0.3 | 体素大小（米） |
| `min_points_number_per_voxel` | int | 1 | 保留体素的最小点数 |
| `min_voxel_cluster_size_for_filtering` | int | 65 | 大簇过滤阈值 |
| `max_points_per_voxel_in_large_cluster` | int | 10 | 大簇中每个体素的最大点数 |
| `max_voxel_cluster_for_output` | int | 800 | 输出簇的最大体素数 |

## 算法选择建议

### 标准欧几里得聚类
- **优点**：精确、稳定、易于理解
- **适用场景**：
  - 中等规模点云（< 50,000 点）
  - 需要高精度的应用
  - 开发和调试阶段

### 体素网格加速聚类
- **优点**：速度快（10-100x）、内存效率高
- **适用场景**：
  - 大规模点云（> 100,000 点）
  - 实时应用
  - 计算资源受限的环境

## 性能优化建议

1. **调整体素大小**：
   - 较大的体素（0.5m）：更快但精度较低
   - 较小的体素（0.2m）：更精确但速度较慢

2. **调整聚类阈值**：
   - 较大的 tolerance：更少的簇，速度更快
   - 较小的 tolerance：更多的簇，更精细

3. **预处理**：
   - 在聚类前进行地面分割可以显著提升性能
   - 使用 ROI 过滤减少处理的点数

## 输出格式

输出的 `DetectedObjectsWithFeature` 消息包含：

- **header**：时间戳和坐标系
- **feature_objects**：检测对象数组，每个对象包含：
  - `feature.cluster`：聚类点云
  - `object.kinematics.pose_with_covariance.pose.position`：质心位置
  - `object.classification`：分类（默认为 UNKNOWN）

## 可视化

使用 RViz2 可视化结果：

```bash
rviz2
```

添加以下显示：
- `PointCloud2` 显示 `/detection/clusters/debug/clusters`（彩色聚类）
- `MarkerArray` 显示检测对象的边界框（需要额外的形状估计模块）

## 下游模块集成

此包的输出可以直接连接到：

1. **形状估计模块**：计算边界框和方向
2. **对象跟踪模块**：跟踪检测到的对象
3. **分类模块**：识别对象类型（车辆、行人等）

## 故障排除

### 问题：没有输出
- 检查输入点云话题是否正确
- 确认点云不为空
- 调整 `min_cluster_size` 参数

### 问题：聚类过多/过少
- 调整 `tolerance` 参数
- 检查 `min_cluster_size` 和 `max_cluster_size`

### 问题：性能不佳
- 切换到体素网格方法
- 增大 `voxel_leaf_size`
- 在聚类前进行地面分割

## 参考

本包基于 Autoware Universe 的实现：
- [autoware_euclidean_cluster](https://github.com/autowarefoundation/autoware.universe/tree/main/perception/autoware_euclidean_cluster)

## 许可证

Apache License 2.0

## 作者

基于 Autoware Universe 代码改编
