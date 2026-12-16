"""Muestra el modelo en RViz con sliders para las ruedas."""
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import Command, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    pkg = FindPackageShare('robot_mecanum_description')
    description = ParameterValue(Command([
        'xacro ', PathJoinSubstitution([pkg, 'urdf', 'robot_mecanum.urdf.xacro']),
        ' hardware:=mock lx:=', LaunchConfiguration('lx'), ' ly:=', LaunchConfiguration('ly')]), value_type=str)
    return LaunchDescription([
        DeclareLaunchArgument('lx', default_value='0.15'),
        DeclareLaunchArgument('ly', default_value='0.15'),
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': description}]),
        Node(package='joint_state_publisher_gui', executable='joint_state_publisher_gui'),
        Node(package='rviz2', executable='rviz2',
             arguments=['-d', PathJoinSubstitution([pkg, 'rviz', 'robot_mecanum.rviz'])]),
    ])
