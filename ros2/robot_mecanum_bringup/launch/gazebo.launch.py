"""Simulación en Gazebo (gz sim Harmonic) con gz_ros2_control y los mismos controladores que el robot real.

  world:=empty (por defecto) | sala   (sala: habitación con paredes y obstáculos, para probar SLAM)

El RPLIDAR simulado publica sensor_msgs/LaserScan en /scan, con frame_id laser, igual que el real.
"""
import os
import sys

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import cmd_vel_adapter, geometry_args, robot_description, spawners  # noqa: E402


def generate_launch_description():
    world = PathJoinSubstitution(
        [FindPackageShare('robot_mecanum_bringup'), 'worlds', [LaunchConfiguration('world'), '.sdf']])
    gz = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([FindPackageShare('ros_gz_sim'), 'launch', 'gz_sim.launch.py'])),
        launch_arguments={'gz_args': ['-r ', world], 'on_exit_shutdown': 'true'}.items())

    return LaunchDescription([
        DeclareLaunchArgument('world', default_value='empty', choices=['empty', 'sala']),
        *geometry_args(),
        gz,
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': robot_description('gazebo'), 'use_sim_time': True}]),
        Node(package='ros_gz_sim', executable='create', output='screen',
             arguments=['-topic', 'robot_description', '-name', 'robot_mecanum', '-z', '0.02']),
        Node(package='ros_gz_bridge', executable='parameter_bridge',
             arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock',
                        '/scan@sensor_msgs/msg/LaserScan[gz.msgs.LaserScan']),
        cmd_vel_adapter(use_sim_time=True),
        *spawners(use_sim_time=True),
    ])
