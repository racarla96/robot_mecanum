"""Navegación autónoma con EasyNav. Se lanza junto a robot.launch.py (modo ros2_control) o gazebo.launch.py.

Argumentos:
  slam:=no              (por defecto) mapa ya hecho: map:=<nombre> y AMCL para localizarse en él
  slam:=slam_toolbox | slamkit   mapear y navegar a la vez: el mapa y la pose (map -> odom) son los del SLAM, que se
                        lanza aparte con slam.launch.py slam:=<el mismo>
  map:=sala             mapa de maps/<map>.yaml (paquete robot_mecanum_navigation); solo con slam:=no
  params_file:=...      parámetros de EasyNav (por defecto config/easynav_mppi_omni.yaml: MPPI holonómico)
  use_sim_time:=false   true con Gazebo
  rviz:=true            abrir RViz (mapa, costmap, camino, objetivo con "2D Goal Pose")

Necesita el TF odom -> base_footprint del mecanum_drive_controller y el LaserScan del RPLIDAR en /scan.
Con slam:=no, EasyNav publica map -> odom (AMCL). Recibe objetivos en /goal_pose (geometry_msgs/PoseStamped, frame map) y manda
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
SLAM_MAP = {'slam_toolbox': '/map', 'slamkit': '/slamware_map'}


def easynav(context):
    pkg = FindPackageShare('robot_mecanum_navigation')
    use_sim_time = LaunchConfiguration('use_sim_time').perform(context).lower() == 'true'
    map_name = LaunchConfiguration('map').perform(context)
    slam = LaunchConfiguration('slam').perform(context)
    # Lo que cambia con los argumentos va en un YAML aparte, que se carga después de params_file.
    text = '/**:\n  ros__parameters:\n    use_sim_time: {}\n'.format('true' if use_sim_time else 'false')
    remappings = [('cmd_vel_stamped', REFERENCE_TOPIC)]
    params = [LaunchConfiguration('params_file')]
    nodes, rviz_remappings = [], []
    if slam == 'no':
        text += ('maps_manager_node:\n  ros__parameters:\n    costmap:\n      map_path_file: maps/{}.yaml\n'
                 .format(map_name))
    else:
        params.append(PathJoinSubstitution(
            [pkg, 'config', 'easynav_slam.yaml']))
        nodes.append(Node(
            package='robot_mecanum_navigation', executable='mapa_slam', output='screen',
            parameters=[{'use_sim_time': use_sim_time}],
            remappings=[('mapa', SLAM_MAP[slam]), ('mapa_easynav', '/maps_manager_node/costmap/incoming_map')]))
        rviz_remappings.append(('/maps_manager_node/costmap/map', SLAM_MAP[slam]))  # ver el mapa del SLAM
    overrides = tempfile.NamedTemporaryFile('w', prefix='easynav_', suffix='.yaml', delete=False)
    overrides.write(text)
    overrides.close()
    return nodes + [
        Node(package='easynav_system', executable='system_main', output='screen',
             parameters=params + [overrides.name], remappings=remappings),
        Node(package='rviz2', executable='rviz2', output='log',
             arguments=['-d', PathJoinSubstitution([pkg, 'rviz', 'navigation.rviz'])],
             parameters=[{'use_sim_time': use_sim_time}], remappings=rviz_remappings,
             condition=IfCondition(LaunchConfiguration('rviz'))),
    ]


def generate_launch_description():
    pkg = FindPackageShare('robot_mecanum_navigation')
    return LaunchDescription([
        DeclareLaunchArgument('slam', default_value='no', choices=['no', *SLAM_MAP],
                              description='SLAM que da el mapa y la pose; no: mapa ya hecho y AMCL'),
        DeclareLaunchArgument('map', default_value='sala', description='Mapa: maps/<map>.yaml'),
        DeclareLaunchArgument('params_file',
                              default_value=PathJoinSubstitution([pkg, 'config', 'easynav_mppi_omni.yaml'])),
        DeclareLaunchArgument('use_sim_time', default_value='false'),
        DeclareLaunchArgument('rviz', default_value='true'),
        OpaqueFunction(function=easynav),
    ])
