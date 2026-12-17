"""Navegación autónoma con EasyNav. Se lanza junto a robot.launch.py (modo ros2_control) o gazebo.launch.py.

Argumentos:
  map:=sala             mapa de maps/<map>.yaml (paquete robot_mecanum_navigation)
  params_file:=...      parámetros de EasyNav (por defecto config/easynav_mppi_omni.yaml: MPPI holonómico)
  use_sim_time:=false   true con Gazebo
  rviz:=true            abrir RViz (mapa, costmap, camino, objetivo con "2D Goal Pose")

Necesita el TF odom -> base_footprint del mecanum_drive_controller y el LaserScan del RPLIDAR en /scan.
EasyNav publica map -> odom (AMCL), recibe objetivos en /goal_pose (geometry_msgs/PoseStamped, frame map) y manda
TwistStamped (con linear.y) directamente a /mecanum_drive_controller/reference.
"""
import tempfile

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

REFERENCE_TOPIC = '/mecanum_drive_controller/reference'


def easynav(context):
    use_sim_time = LaunchConfiguration('use_sim_time').perform(context).lower() == 'true'
    map_name = LaunchConfiguration('map').perform(context)
    # Lo que cambia con los argumentos va en un YAML aparte, que se carga después de params_file.
    overrides = tempfile.NamedTemporaryFile('w', prefix='easynav_', suffix='.yaml', delete=False)
    overrides.write(
        '/**:\n  ros__parameters:\n    use_sim_time: {}\n'
        'maps_manager_node:\n  ros__parameters:\n    costmap:\n      map_path_file: maps/{}.yaml\n'
        .format('true' if use_sim_time else 'false', map_name))
    overrides.close()
    return [Node(
        package='easynav_system', executable='system_main', output='screen',
        parameters=[LaunchConfiguration('params_file'), overrides.name],
        remappings=[('cmd_vel_stamped', REFERENCE_TOPIC)])]


def generate_launch_description():
    pkg = FindPackageShare('robot_mecanum_navigation')
    return LaunchDescription([
        DeclareLaunchArgument('map', default_value='sala', description='Mapa: maps/<map>.yaml'),
        DeclareLaunchArgument('params_file',
                              default_value=PathJoinSubstitution([pkg, 'config', 'easynav_mppi_omni.yaml'])),
        DeclareLaunchArgument('use_sim_time', default_value='false'),
        DeclareLaunchArgument('rviz', default_value='true'),
        OpaqueFunction(function=easynav),
        Node(package='rviz2', executable='rviz2', output='log',
             arguments=['-d', PathJoinSubstitution([pkg, 'rviz', 'navigation.rviz'])],
             parameters=[{'use_sim_time': LaunchConfiguration('use_sim_time')}],
             condition=IfCondition(LaunchConfiguration('rviz'))),
    ])

