# 快速参考卡片

## 🚀 一键启动

```bash
# 编译
cd /home/wudi/autoware_lidar_detect
colcon build --packages-select lidar_cluster_detection
source install/setup.bash

# 运行（加速版，推荐）
ros2 launch lidar_cluster_detection full_perception.launch.py clustering_method:=voxel_grid
```

## 📊 输入输出

| 项目 | 值 |
|------|-----|
| **输入话题** | `/sensing/lidar/concatenated/pointcloud` |
| **输入类型** | `sensor_msgs/PointCloud2` |
| **输出话题** | `/perception/object_recognition/detection/objects` |
| **输出类型** | `autoware_perception_msgs/DetectedObjects` |

## 🔧 关键参数

```yaml
# 启用/禁用模块
enable_ground_segmentation: true    # 地面分割
enable_shape_estimation: true       # 形状估计

# 聚类方法
clustering_method: "voxel_grid"     # 或 "standard"

# 聚类参数
tolerance: 0.7                      # 聚类距离
min_cluster_size: 10                # 最小簇大小
max_cluster_size: 3000              # 最大簇大小
```

## 📁 重要文件

| 文件 | 用途 |
|------|------|
| `FULL_PERCEPTION_GUIDE.md` | 📖 完整使用指南 |
| `IMPLEMENTATION_SUMMARY.md` | 📝 实现总结 |
| `BUILD_INSTRUCTIONS.md` | 🔨 编译说明 |
| `README.md` | 📚 项目概览 |

## 🐛 调试话题

```bash
# 查看地面分割结果
ros2 topic echo /debug/non_ground_pointcloud

# 查看聚类数量
ros2 topic hz /debug/clusters

# 查看最终输出
ros2 topic echo /perception/object_recognition/detection/objects
```

## ⚡ 性能

| 版本 | 频率 | 适用场景 |
|------|------|---------|
| 标准版 | 13-33 Hz | 中等点云 |
| 加速版 | 33-83 Hz | 大规模点云 |

## 🎯 常见问题

**Q: 没有检测到物体？**
A: 检查 `min_cluster_size` 参数，可能设置太大

**Q: 聚类太多？**
A: 增大 `tolerance` 参数（如 0.7 → 1.0）

**Q: 性能不够？**
A: 使用 `voxel_grid` 方法，或增大 `voxel_leaf_size`

## 📞 获取帮助

1. 查看 `FULL_PERCEPTION_GUIDE.md`
2. 查看 `BUILD_INSTRUCTIONS.md`
3. 提交 GitHub Issue
