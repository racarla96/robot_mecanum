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
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import control_nodes, geometry_args, mode_arg  # noqa: E402


def generate_launch_description():
    return LaunchDescription([
        mode_arg(),
        DeclareLaunchArgument('port', default_value='/dev/ttyACM0'),
        DeclareLaunchArgument('baud', default_value='115200'),
        *geometry_args(),
        DeclareLaunchArgument('fake_due', default_value='false'),

        # Puente serie con el Due (ros2serial), o el simulador del Due.
        Node(package='rosserial_server', executable='serial_node', name='rosserial_server', output='screen',
             parameters=[{'port': LaunchConfiguration('port'), 'baud': LaunchConfiguration('baud')}],
             condition=UnlessCondition(LaunchConfiguration('fake_due'))),
        Node(package='robot_mecanum_bringup', executable='fake_due', output='screen',
             parameters=[{'lx': LaunchConfiguration('lx'), 'ly': LaunchConfiguration('ly')}],
             condition=IfCondition(LaunchConfiguration('fake_due'))),

        *control_nodes(),
    ])
