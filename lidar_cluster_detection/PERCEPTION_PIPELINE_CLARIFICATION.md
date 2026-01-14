# 感知流程说明 - 重要更正

## ✅ 正确的 Autoware 感知流程

我们的模块是 **Detection（检测）模块**，不是直接输出给 Planner！

### 完整的感知流程

```
1. Detection（检测）← 我们的模块
   输入: 原始点云
   输出: DetectedObjects（位置、姿态、边界框、分类）
   ↓
2. Tracking（跟踪）← Autoware 模块
   输入: DetectedObjects
   输出: TrackedObjects（+ 速度、加速度、目标ID）
   ↓
3. Prediction（预测）← Autoware 模块
   输入: TrackedObjects
   输出: PredictedObjects（+ 未来轨迹、概率）
   ↓
4. Planning（规划）← Planner
   输入: PredictedObjects
   输出: 规划路径
```

---

## 📊 我们的模块定位

### 我们实现的是：Detection 模块

**功能**:
- ✅ 地面分割
- ✅ 点云聚类
- ✅ 形状估计（边界框）
- ✅ 简单分类

**输出**:
- 消息类型: `autoware_perception_msgs::msg::DetectedObjects`
- 话题名称: `/perception/object_recognition/detection/objects`
- 包含信息:
  - 物体位置（x, y, z）
  - 物体姿态（四元数）
  - 边界框尺寸（长、宽、高）
  - 物体分类（CAR, TRUCK, PEDESTRIAN等）
  - 存在概率

**不包含**:
- ❌ 速度信息（由 Tracking 模块添加）
- ❌ 目标 ID（由 Tracking 模块添加）
- ❌ 预测轨迹（由 Prediction 模块添加）

---

## 🔗 与 Autoware 的集成

### 方式 1: 完整集成（推荐）

```
我们的 Detection 模块
    ↓ /perception/object_recognition/detection/objects
Autoware Tracking 模块
    ↓ /perception/object_recognition/tracking/objects
Autoware Prediction 模块
    ↓ /perception/object_recognition/objects
Planner
```

**启动命令**:
```bash
# 1. 启动我们的检测模块
ros2 launch lidar_cluster_detection full_perception.launch.py

# 2. 启动 Autoware 的跟踪模块
ros2 launch autoware_multi_object_tracker multi_object_tracker.launch.xml

# 3. 启动 Autoware 的预测模块
ros2 launch autoware_map_based_prediction map_based_prediction.launch.xml

# 4. 启动 Planner
ros2 launch autoware_planning_launch planning.launch.xml
```

### 方式 2: 独立使用（开发调试）

如果你只想测试检测功能，不需要跟踪和预测：

```bash
# 只运行检测模块
ros2 launch lidar_cluster_detection full_perception.launch.py

# 查看检测结果
ros2 topic echo /perception/object_recognition/detection/objects
```

---

## 📋 消息格式对比

### DetectedObjects（我们的输出）

```cpp
autoware_perception_msgs::msg::DetectedObjects
{
  Header header;
  DetectedObject[] objects;
  {
    ObjectClassification[] classification;  // 分类
    Kinematics kinematics;
    {
      PoseWithCovariance pose_with_covariance;  // 位置和姿态
      // 注意：速度字段存在但为空！
    }
    Shape shape;  // 边界框
    float existence_probability;
  }
}
```

### TrackedObjects（Tracking 模块输出）

```cpp
autoware_perception_msgs::msg::TrackedObjects
{
  Header header;
  TrackedObject[] objects;
  {
    uuid_msgs::msg::UniqueID object_id;  // ← 新增：唯一ID
    ObjectClassification[] classification;
    Kinematics kinematics;
    {
      PoseWithCovariance pose_with_covariance;
      TwistWithCovariance twist_with_covariance;  // ← 新增：速度
      AccelWithCovariance accel_with_covariance;  // ← 新增：加速度
    }
    Shape shape;
    float existence_probability;
  }
}
```

### PredictedObjects（Prediction 模块输出，给 Planner）

```cpp
autoware_perception_msgs::msg::PredictedObjects
{
  Header header;
  PredictedObject[] objects;
  {
    uuid_msgs::msg::UniqueID object_id;
    ObjectClassification[] classification;
    Kinematics kinematics;  // 当前状态
    Shape shape;
    float existence_probability;
    PredictedPath[] predicted_paths;  // ← 新增：预测轨迹
    {
      Path path;  // 未来位置序列
      float confidence;  // 概率
      float time_step;  // 时间间隔
    }
  }
}
```

---

## 🎯 关键区别

| 信息 | Detection | Tracking | Prediction |
|------|-----------|----------|------------|
| 位置 | ✅ | ✅ | ✅ |
| 姿态 | ✅ | ✅ | ✅ |
| 边界框 | ✅ | ✅ | ✅ |
| 分类 | ✅ | ✅ | ✅ |
| **速度** | ❌ | ✅ | ✅ |
| **目标ID** | ❌ | ✅ | ✅ |
| **预测轨迹** | ❌ | ❌ | ✅ |

---

## 🚀 正确的使用方式

### 场景 1: 完整的自动驾驶系统

```bash
# 使用我们的检测 + Autoware 的跟踪和预测
ros2 launch lidar_cluster_detection full_perception.launch.py \
  output_topic:=/perception/object_recognition/detection/objects

# Autoware 会自动订阅这个话题并进行跟踪和预测
```

### 场景 2: 只做检测（开发测试）

```bash
# 只运行检测，查看结果
ros2 launch lidar_cluster_detection full_perception.launch.py

# 可视化检测结果
rviz2
```

### 场景 3: 自己实现跟踪（高级用户）

如果你想自己实现跟踪模块：

```cpp
// 订阅我们的检测输出
auto sub = node->create_subscription<autoware_perception_msgs::msg::DetectedObjects>(
  "/perception/object_recognition/detection/objects",
  10,
  [](const autoware_perception_msgs::msg::DetectedObjects::SharedPtr msg) {
    // 在这里实现你的跟踪算法
    // 添加速度估计、目标关联等
  }
);
```

---

## 📚 相关 Autoware 模块

如果你想使用完整的 Autoware 感知流程：

1. **Tracking 模块**: `autoware_multi_object_tracker`
   - 功能：多目标跟踪、速度估计、数据关联
   - 输入：DetectedObjects
   - 输出：TrackedObjects

2. **Prediction 模块**: `autoware_map_based_prediction`
   - 功能：基于地图的轨迹预测
   - 输入：TrackedObjects
   - 输出：PredictedObjects

3. **Planning 模块**: `autoware_planning`
   - 功能：路径规划、避障
   - 输入：PredictedObjects
   - 输出：规划路径

---

## ✅ 总结

1. ✅ **我们的模块是 Detection 模块**，不是直接给 Planner
2. ✅ **输出 DetectedObjects**，包含位置、姿态、边界框、分类
3. ✅ **下游是 Tracking 模块**，会添加速度和 ID
4. ✅ **Tracking 输出给 Prediction**，会添加未来轨迹
5. ✅ **Prediction 输出给 Planner**，包含完整的预测信息

**我们的定位是正确的！** 我们实现了 Detection 模块，这是感知流程的第一步。

如果你需要完整的感知流程，需要配合 Autoware 的 Tracking 和 Prediction 模块使用。
