import launch
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    # Declare launch arguments
    input_topic_arg = DeclareLaunchArgument(
        'input_topic',
        default_value='/rslidar_points_prev',
        description='Input point cloud topic'
    )

    use_rviz_arg = DeclareLaunchArgument(
        'use_rviz',
        default_value='true',
        description='Launch RViz2'
    )

    # Get package share directory
    pkg_share = FindPackageShare('lidar_cluster_detection')

    # Perception node
    lidar_perception_node = Node(
        package='lidar_cluster_detection',
        executable='lidar_perception_node',
        name='lidar_perception_node',
        output='screen',
        parameters=[
            PathJoinSubstitution([
                pkg_share,
                'config',
                'complete_pipeline.param.yaml'
            ])
        ],
        remappings=[
            ('input', LaunchConfiguration('input_topic')),
            ('output/objects', '/perception/object_recognition/objects'),
        ]
    )

    # Visualization node
    visualization_node = Node(
        package='lidar_cluster_detection',
        executable='visualization_node',
        name='visualization_node',
        output='screen',
        parameters=[
            {'show_velocity': True},
            {'show_label': True},
            {'show_id': True},
            {'show_predicted_path': True},
            {'bbox_line_width': 0.1},
            {'text_scale': 1.0},
            {'velocity_scale': 1.0},
        ],
        remappings=[
            ('input/objects', '/perception/object_recognition/objects'),
            ('output/markers', '/visualization/markers'),
        ]
    )

    # RViz2
    rviz_node = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=[
            '-d', PathJoinSubstitution([
                pkg_share,
                'rviz',
                'default.rviz'
            ])
        ],
        condition=launch.conditions.IfCondition(LaunchConfiguration('use_rviz'))
    )

    return launch.LaunchDescription([
        input_topic_arg,
        use_rviz_arg,
        lidar_perception_node,
        visualization_node,
        rviz_node,
    ])
