import launch
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    # Declare launch arguments
    clustering_method_arg = DeclareLaunchArgument(
        'clustering_method',
        default_value='standard',
        description='Clustering method: standard or voxel_grid'
    )

    input_topic_arg = DeclareLaunchArgument(
        'input_topic',
        default_value='/rslidar_points_prev',
        description='Input point cloud topic'
    )

    output_topic_arg = DeclareLaunchArgument(
        'output_topic',
        default_value='/perception/object_recognition/detection/clustering/clusters',
        description='Output detected objects topic'
    )

    # Get package share directory
    pkg_share = FindPackageShare('lidar_cluster_detection')

    # Select config file based on clustering method
    clustering_method = LaunchConfiguration('clustering_method')

    # Create node with conditional config loading
    cluster_detection_node = Node(
        package='lidar_cluster_detection',
        executable='cluster_detection_node',
        name='cluster_detection_node',
        output='screen',
        parameters=[
            PathJoinSubstitution([
                pkg_share,
                'config',
                [clustering_method, '_clustering.param.yaml']
            ])
        ],
        remappings=[
            ('input', LaunchConfiguration('input_topic')),
            ('output', LaunchConfiguration('output_topic')),
        ]
    )

    return launch.LaunchDescription([
        clustering_method_arg,
        input_topic_arg,
        output_topic_arg,
        cluster_detection_node,
    ])
