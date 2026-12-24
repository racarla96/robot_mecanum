"""El robot real con MVSim en el lugar del Arduino Due, los motores y el lidar.

  world:=empty (por defecto) | sala | departamento_disa
                                      sala: habitación con paredes y obstáculos, para probar SLAM
                                      departamento_disa: el mapa del departamento hecho con el robot real
  mode:=ros2_control | autonomo       los mismos modos que robot.launch.py
  headless:=true                      sin ventana
  imu:=true (por defecto) | false     odometría con ruedas + IMU, o solo con las ruedas

Necesita MVSim con la clase de vehículo "mecanum" (ruedas con rodillos), ver mvsim/README.md.

MVSim ejecuta el Due simulado (robot_mecanum_sim), que tiene los topics del Due: wheel_cmd, cmd_vel -> wheel_state,
odom_twist y battery_state. Lo demás es lo mismo que lanza robot.launch.py: el plugin RobotMecanumSystem, los mismos
controladores y las mismas interfaces. MVSim publica además /scan, /imu/data_raw, /clock y la pose real en /base_pose_ground_truth.
"""
import os
import sys

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, SetEnvironmentVariable
from launch.conditions import IfCondition
from launch.substitutions import EqualsSubstitution, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import LASER_ARGS, control_nodes, geometry_args, imu_arg, mode_arg  # noqa: E402


def generate_launch_description():
    bringup = FindPackageShare('robot_mecanum_bringup')

    # El mundo lee la geometría de estas variables (mvsim/*.world.xml):
    env = [SetEnvironmentVariable('ROBOT_MECANUM_' + name.upper(), LaunchConfiguration(name))
           for name in ('lx', 'ly') + LASER_ARGS]
    env.append(SetEnvironmentVariable(
        'ROBOT_MECANUM_MESHES', PathJoinSubstitution([FindPackageShare('robot_mecanum_description'), 'meshes'])))
    # departamento_disa usa como paredes un mapa de robot_mecanum_navigation. Los demás mundos funcionan sin ese paquete:
    env.append(SetEnvironmentVariable(
        'ROBOT_MECANUM_MAPS', PathJoinSubstitution([FindPackageShare('robot_mecanum_navigation'), 'maps']),
        condition=IfCondition(EqualsSubstitution(LaunchConfiguration('world'), 'departamento_disa'))))

    mvsim = Node(
        # Sin "name": así el controlador del Due simulado, que vive en este proceso, conserva su nombre.
        package='mvsim', executable='mvsim_node', output='screen',
        parameters=[{
            'world_file': PathJoinSubstitution([bringup, 'mvsim', [LaunchConfiguration('world'), '.world.xml']]),
            'headless': LaunchConfiguration('headless'),
            # El controller_manager de MVSim va en /robot_mecanum, para no chocar con el del robot:
            'force_publish_vehicle_namespace': True,
            # Los frames de los sensores los publica robot_state_publisher desde el URDF:
            'publish_sensor_tf': False,
        }],
        remappings=[
            ('/robot_mecanum/laser', '/scan'),
            ('/robot_mecanum/imu_link', '/imu/data_raw'),
            ('/robot_mecanum/base_pose_ground_truth', '/base_pose_ground_truth'),
        ])

    return LaunchDescription([
        DeclareLaunchArgument('world', default_value='empty', choices=['empty', 'sala', 'departamento_disa']),
        DeclareLaunchArgument('headless', default_value='false'),
        mode_arg(),
        imu_arg('true'),
        *geometry_args(),
        *env,
        mvsim,
        Node(package='controller_manager', executable='spawner',
             arguments=['due', '--controller-manager', '/robot_mecanum/controller_manager']),
        *control_nodes(use_sim_time=True),
    ])
