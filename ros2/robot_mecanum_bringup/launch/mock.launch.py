"""ros2_control con hardware simulado (mock_components): prueba los controladores sin robot ni Gazebo."""
import os
import sys

from launch import LaunchDescription
from launch_ros.actions import Node

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import TF_ODOM_REMAP, cmd_vel_adapter, geometry_args, controllers_file, robot_description, spawners  # noqa: E402


def generate_launch_description():
    return LaunchDescription([
        *geometry_args(),
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': robot_description('mock')}]),
        Node(package='controller_manager', executable='ros2_control_node', output='screen',
             parameters=[controllers_file()],
             remappings=[('~/robot_description', '/robot_description'), TF_ODOM_REMAP]),
        cmd_vel_adapter(),
        *spawners(),
    ])
