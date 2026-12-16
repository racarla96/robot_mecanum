"""Robot real: Arduino Due por ros2serial.

  mode:=ros2_control  (por defecto) mecanum_drive_controller en el PC; el Due recibe wheel_cmd.
  mode:=autonomo      sin ros2_control; el Due recibe /cmd_vel y hace la cinemática.

En los dos modos el robot se manda publicando geometry_msgs/Twist en /cmd_vel.
Con fake_due:=true se sustituye el Due por un simulador (scripts/fake_due.py) para probar sin hardware.
"""
import os
import sys

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition, UnlessCondition
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import cmd_vel_adapter, controllers_file, robot_description, spawners  # noqa: E402


def generate_launch_description():
    with_control = IfCondition(PythonExpression(["'", LaunchConfiguration('mode'), "' == 'ros2_control'"]))

    return LaunchDescription([
        DeclareLaunchArgument('mode', default_value='ros2_control', choices=['ros2_control', 'autonomo']),
        DeclareLaunchArgument('port', default_value='/dev/ttyACM0'),
        DeclareLaunchArgument('baud', default_value='115200'),
        DeclareLaunchArgument('lx', default_value='0.15'),
        DeclareLaunchArgument('ly', default_value='0.15'),
        DeclareLaunchArgument('fake_due', default_value='false'),

        # Puente serie con el Due (ros2serial), o el simulador del Due.
        Node(package='rosserial_server', executable='serial_node', name='rosserial_server', output='screen',
             parameters=[{'port': LaunchConfiguration('port'), 'baud': LaunchConfiguration('baud')}],
             condition=UnlessCondition(LaunchConfiguration('fake_due'))),
        Node(package='robot_mecanum_bringup', executable='fake_due', output='screen',
             parameters=[{'lx': LaunchConfiguration('lx'), 'ly': LaunchConfiguration('ly')}],
             condition=IfCondition(LaunchConfiguration('fake_due'))),

        # Solo en modo ros2_control.
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': robot_description('real')}], condition=with_control),
        Node(package='controller_manager', executable='ros2_control_node', output='screen',
             parameters=[controllers_file()],
             remappings=[('~/robot_description', '/robot_description')], condition=with_control),
        cmd_vel_adapter(condition=with_control),
        *spawners(condition=with_control),
    ])
