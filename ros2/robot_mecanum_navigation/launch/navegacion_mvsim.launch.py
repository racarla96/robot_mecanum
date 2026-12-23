"""Todo en uno: el robot en MVSim y EasyNav navegando con un mapa ya hecho (se localiza en él con AMCL).

  ros2 launch robot_mecanum_navigation navegacion_mvsim.launch.py

En RViz, "2D Goal Pose" manda un objetivo. El robot aparece en el origen del mapa, que es donde AMCL lo espera.

Argumentos: world:=departamento_disa | sala (el mundo y el mapa tienen el mismo nombre), headless:=false (ventana de
MVSim), rviz:=true.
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
        DeclareLaunchArgument('world', default_value='departamento_disa', choices=['departamento_disa', 'sala']),
        DeclareLaunchArgument('headless', default_value='false'),
        DeclareLaunchArgument('rviz', default_value='true'),
        include('robot_mecanum_navigation', 'navigation.launch.py', {
            'slam': 'no', 'map': LaunchConfiguration('world'), 'use_sim_time': 'true',
            'rviz': LaunchConfiguration('rviz')}),
        include('robot_mecanum_bringup', 'mvsim.launch.py', {
            'world': LaunchConfiguration('world'), 'headless': LaunchConfiguration('headless')}),
    ])
