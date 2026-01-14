# 编译说明和依赖解决方案

## 当前状态

已成功创建完整的激光雷达聚类检测包，包含：
- ✅ 标准欧几里得聚类实现
- ✅ 体素网格加速聚类实现
- ✅ ROS2 节点和接口
- ✅ 配置文件和启动文件
- ✅ 完整文档

## 编译问题

编译时遇到缺少 `tier4_perception_msgs` 包的问题。这个包是 Autoware 的消息定义包。

## 解决方案

### 方案 1：安装完整的 Autoware 依赖（推荐）

如果你想使用完整的 Autoware 生态系统：

```bash
# 1. 克隆 autoware 仓库（如果还没有）
cd ~
git clone https://github.com/autowarefoundation/autoware.git

# 2. 安装依赖
cd autoware
./setup-dev-env.sh

# 3. 导入依赖仓库
mkdir src
vcs import src < autoware.repos

# 4. 安装 rosdep 依赖
rosdep update
rosdep install -y --from-paths src --ignore-src --rosdistro $ROS_DISTRO

# 5. 编译
colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release

# 6. Source 环境
source install/setup.bash

# 7. 将我们的包链接到 autoware workspace
cd ~/autoware/src
ln -s /home/wudi/autoware_lidar_detect/lidar_cluster_detection .

# 8. 重新编译
cd ~/autoware
colcon build --packages-select lidar_cluster_detection
```

### 方案 2：单独编译消息包

如果只想编译我们的检测包：

```bash
# 1. 克隆必要的消息定义包
cd /home/wudi/autoware_lidar_detect
git clone https://github.com/tier4/tier4_autoware_msgs.git

# 2. 编译消息包
colcon build --packages-select tier4_perception_msgs autoware_perception_msgs

# 3. Source 环境
source install/setup.bash

# 4. 编译我们的包
colcon build --packages-select lidar_cluster_detection
```

### 方案 3：使用标准 ROS2 消息（简化版本）

如果不需要完整的 Autoware 兼容性，可以修改代码使用标准 ROS2 消息：

这需要修改代码，将 `tier4_perception_msgs::msg::DetectedObjectsWithFeature` 替换为标准的 `sensor_msgs::msg::PointCloud2` 数组或自定义消息。

## 推荐的工作流程

### 如果你有完整的 Autoware 环境：

```bash
# 1. 进入 autoware workspace
cd ~/autoware

# 2. 将我们的包复制或链接到 src 目录
cp -r /home/wudi/autoware_lidar_detect/lidar_cluster_detection src/

# 3. 编译
colcon build --packages-select lidar_cluster_detection

# 4. Source 环境
source install/setup.bash

# 5. 运行
ros2 launch lidar_cluster_detection cluster_detection.launch.py
```

### 如果你想独立使用：

```bash
# 1. 安装必要的消息包
cd /home/wudi/autoware_lidar_detect

# 2. 克隆消息定义
git clone https://github.com/tier4/tier4_autoware_msgs.git
git clone https://github.com/autowarefoundation/autoware_msgs.git

# 3. 编译所有依赖
colcon build --packages-up-to lidar_cluster_detection

# 4. Source 环境
source install/setup.bash

# 5. 运行
ros2 launch lidar_cluster_detection cluster_detection.launch.py
```

## 所需的 ROS2 包

- `sensor_msgs` - 标准 ROS2 包
- `geometry_msgs` - 标准 ROS2 包
- `pcl_conversions` - PCL 转换
- `libpcl-all-dev` - PCL 库
- `autoware_perception_msgs` - Autoware 消息定义
- `tier4_perception_msgs` - Tier4 消息定义

## 验证安装

编译成功后，可以通过以下命令验证：

```bash
# 检查节点是否可用
ros2 pkg list | grep lidar_cluster_detection

# 检查可执行文件
ros2 pkg executables lidar_cluster_detection

# 查看节点信息
ros2 run lidar_cluster_detection cluster_detection_node --ros-args --help
```

## 下一步

1. 解决依赖问题（选择上述方案之一）
2. 编译包
3. 准备测试数据（rosbag 或实时激光雷达）
4. 运行检测节点
5. 可视化结果（使用 RViz2）

## 需要帮助？

如果遇到问题，请提供：
- ROS2 版本（`echo $ROS_DISTRO`）
- 错误信息
- 你选择的解决方案
