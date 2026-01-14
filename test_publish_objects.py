#!/usr/bin/env python3
"""
测试脚本：发布模拟的PredictedObjects数据
用于测试可视化节点是否正常工作
"""

import rclpy
from rclpy.node import Node
from lidar_cluster_detection.msg import PredictedObjects, PredictedObject, ObjectClassification, Shape
from geometry_msgs.msg import PoseWithCovariance, TwistWithCovariance, Pose, Twist, Point, Quaternion, Vector3
from std_msgs.msg import Header
from unique_identifier_msgs.msg import UUID
import math


class TestObjectPublisher(Node):
    def __init__(self):
        super().__init__('test_object_publisher')

        self.publisher_ = self.create_publisher(
            PredictedObjects,
            '/perception/object_recognition/objects',
            10
        )

        # 每0.1秒发布一次
        self.timer = self.create_timer(0.1, self.publish_test_objects)
        self.counter = 0

        self.get_logger().info('测试物体发布节点已启动')
        self.get_logger().info('发布到: /perception/object_recognition/objects')

    def publish_test_objects(self):
        msg = PredictedObjects()
        msg.header = Header()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = 'rslidar'

        # 创建3个测试物体
        # 物体1: 汽车 - 前方10米
        obj1 = self.create_test_object(
            x=10.0, y=0.0, z=0.0,
            yaw=0.0,
            vx=5.0, vy=0.0,
            length=4.5, width=1.8, height=1.5,
            label=1,  # CAR
            obj_id=0
        )
        msg.objects.append(obj1)

        # 物体2: 行人 - 左侧5米
        obj2 = self.create_test_object(
            x=5.0, y=3.0, z=0.0,
            yaw=1.57,  # 90度
            vx=0.0, vy=1.0,
            length=0.6, width=0.6, height=1.7,
            label=6,  # PEDESTRIAN
            obj_id=1
        )
        msg.objects.append(obj2)

        # 物体3: 卡车 - 右侧8米（运动的）
        t = self.counter * 0.1
        obj3 = self.create_test_object(
            x=8.0 + math.sin(t) * 2.0,
            y=-4.0 + math.cos(t) * 2.0,
            z=0.0,
            yaw=t,
            vx=2.0 * math.cos(t),
            vy=-2.0 * math.sin(t),
            length=8.0, width=2.5, height=3.0,
            label=2,  # TRUCK
            obj_id=2
        )
        msg.objects.append(obj3)

        self.publisher_.publish(msg)
        self.counter += 1

        if self.counter % 10 == 0:  # 每秒打印一次
            self.get_logger().info(f'已发布 {len(msg.objects)} 个测试物体')

    def create_test_object(self, x, y, z, yaw, vx, vy, length, width, height, label, obj_id):
        obj = PredictedObject()

        # UUID
        obj.object_id = UUID()
        obj.object_id.uuid = [obj_id] * 16

        # 存在概率
        obj.existence_probability = 0.95

        # 分类
        classification = ObjectClassification()
        classification.label = label
        classification.probability = 0.9
        obj.classification.append(classification)

        # 位姿
        obj.kinematics_pose_with_covariance = PoseWithCovariance()
        obj.kinematics_pose_with_covariance.pose.position = Point(x=x, y=y, z=z)

        # 四元数表示yaw角
        obj.kinematics_pose_with_covariance.pose.orientation = Quaternion(
            x=0.0,
            y=0.0,
            z=math.sin(yaw / 2.0),
            w=math.cos(yaw / 2.0)
        )

        # 速度
        obj.kinematics_twist_with_covariance = TwistWithCovariance()
        obj.kinematics_twist_with_covariance.twist.linear = Vector3(x=vx, y=vy, z=0.0)
        obj.kinematics_twist_with_covariance.twist.angular = Vector3(x=0.0, y=0.0, z=0.0)

        # 形状
        obj.shape = Shape()
        obj.shape.type = 0  # BOUNDING_BOX
        obj.shape.dimensions = Vector3(x=length, y=width, z=height)

        return obj


def main(args=None):
    rclpy.init(args=args)
    node = TestObjectPublisher()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
