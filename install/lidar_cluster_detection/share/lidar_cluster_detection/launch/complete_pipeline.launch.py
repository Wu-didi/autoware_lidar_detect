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

    output_topic_arg = DeclareLaunchArgument(
        'output_topic',
        default_value='/perception/object_recognition/objects',
        description='Output predicted objects topic (for Planner)'
    )

    # Get package share directory
    pkg_share = FindPackageShare('lidar_cluster_detection')

    # Create node with complete pipeline config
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
            ('output/objects', LaunchConfiguration('output_topic')),
        ]
    )

    return launch.LaunchDescription([
        input_topic_arg,
        output_topic_arg,
        lidar_perception_node,
    ])
