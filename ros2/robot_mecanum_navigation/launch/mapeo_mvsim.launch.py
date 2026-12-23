"""Todo en uno: el robot en MVSim, slam_toolbox haciendo el mapa y EasyNav navegando por él a la vez.

  ros2 launch robot_mecanum_navigation mapeo_mvsim.launch.py

En RViz, "2D Goal Pose" manda un objetivo, también en zona aún sin ver mientras esté dentro del rectángulo del mapa. El
mapa crece mientras el robot se mueve y EasyNav replanifica con lo que va descubriendo.

Argumentos: world:=sala | empty | departamento_disa, headless:=false (ventana de MVSim), rviz:=true.
"""
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare


def include(package, name, arguments):
    return IncludeLaunchDescription(
        PythonLaunchDescriptionSource(PathJoinSubstitution([FindPackageShare(package), 'launch', name])),
        launch_arguments=arguments.items())


def generate_launch_description():
    return LaunchDescription([
        DeclareLaunchArgument('world', default_value='sala', choices=['empty', 'sala', 'departamento_disa']),
        DeclareLaunchArgument('headless', default_value='false'),
        DeclareLaunchArgument('rviz', default_value='true'),
        include('robot_mecanum_navigation', 'navigation.launch.py', {
            'slam': 'slam_toolbox', 'use_sim_time': 'true', 'rviz': LaunchConfiguration('rviz')}),
        include('robot_mecanum_bringup', 'slam.launch.py', {
            'slam': 'slam_toolbox', 'lidar': 'false', 'use_sim_time': 'true', 'rviz': 'false'}),
        include('robot_mecanum_bringup', 'mvsim.launch.py', {
            'world': LaunchConfiguration('world'), 'headless': LaunchConfiguration('headless')}),
    ])
