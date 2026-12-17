"""Simulación en MVSim con ros2_control y los mismos controladores que el robot real.

  world:=empty (por defecto) | sala   (sala: habitación con paredes y obstáculos, para probar SLAM)
  headless:=true                      sin ventana

Necesita MVSim con la clase de vehículo "mecanum" (ruedas con rodillos), ver mvsim/README.md.

MVSim crea el controller_manager dentro de su nodo y enlaza las articulaciones del bloque <ros2_control> del URDF
(publicado por robot_state_publisher) con las ruedas simuladas, sea cual sea su plugin. Interfaces, igual que el
robot real y Gazebo: /cmd_vel (Twist), /mecanum_drive_controller/odometry, TF odom -> base_footprint,
/joint_states y /scan (LaserScan, frame laser). MVSim publica además /clock y la pose real en
/base_pose_ground_truth.
"""
import os
import sys
import tempfile

import yaml
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, SetEnvironmentVariable
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import LASER_ARGS, cmd_vel_adapter, geometry_args, robot_description, spawners  # noqa: E402


def sim_time_controllers(context):
    """config/controllers.yaml con use_sim_time: true en cada nodo (el mismo fichero sirve al robot real)."""
    src = os.path.join(
        FindPackageShare('robot_mecanum_bringup').perform(context), 'config', 'controllers.yaml')
    with open(src) as f:
        params = yaml.safe_load(f)
    for node in params.values():
        node.setdefault('ros__parameters', {})['use_sim_time'] = True
    out = os.path.join(tempfile.mkdtemp(prefix='robot_mecanum_mvsim_'), 'controllers.yaml')
    with open(out, 'w') as f:
        yaml.safe_dump(params, f)
    return [SetEnvironmentVariable('ROBOT_MECANUM_CONTROLLERS_YAML', out)]


def generate_launch_description():
    world = PathJoinSubstitution(
        [FindPackageShare('robot_mecanum_bringup'), 'mvsim', [LaunchConfiguration('world'), '.world.xml']])

    # El mundo lee la geometría de estas variables (mvsim/*.world.xml):
    env = [SetEnvironmentVariable('ROBOT_MECANUM_' + name.upper(), LaunchConfiguration(name))
           for name in ('lx', 'ly') + LASER_ARGS]

    mvsim = Node(
        # Sin "name": así los nodos de los controladores, que viven en este proceso, conservan su nombre.
        package='mvsim', executable='mvsim_node', output='screen',
        parameters=[{
            'world_file': world,
            'headless': LaunchConfiguration('headless'),
            # Los frames de los sensores los publica robot_state_publisher desde el URDF:
            'publish_sensor_tf': False,
        }],
        remappings=[
            # El lidar se llama "laser" en MVSim (topic y frame); el topic del robot real es /scan.
            ('/laser', '/scan'),
            # mecanum_drive_controller publica el TF odom -> base_footprint en ~/tf_odometry.
            ('/mecanum_drive_controller/tf_odometry', '/tf'),
        ])

    return LaunchDescription([
        DeclareLaunchArgument('world', default_value='empty', choices=['empty', 'sala']),
        DeclareLaunchArgument('headless', default_value='false'),
        *geometry_args(),
        *env,
        OpaqueFunction(function=sim_time_controllers),
        # El URDF de 'mock' vale: MVSim enlaza sus articulaciones sin cargar el plugin de hardware.
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': robot_description('mock'), 'use_sim_time': True}]),
        mvsim,
        cmd_vel_adapter(use_sim_time=True),
        *spawners(use_sim_time=True),
    ])
