"""Piezas comunes de los launch del robot mecanum."""
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch_ros.substitutions import FindPackageShare


def controllers_file():
    return PathJoinSubstitution([FindPackageShare('robot_mecanum_bringup'), 'config', 'controllers.yaml'])


def robot_description(hardware):
    xacro_file = PathJoinSubstitution(
        [FindPackageShare('robot_mecanum_description'), 'urdf', 'robot_mecanum.urdf.xacro'])
    return ParameterValue(Command([
        FindExecutable(name='xacro'), ' ', xacro_file,
        ' hardware:=', hardware,
        ' lx:=', LaunchConfiguration('lx'),
        ' ly:=', LaunchConfiguration('ly'),
        ' controllers_file:=', controllers_file(),
    ]), value_type=str)


def spawners(use_sim_time=False, condition=None):
    common = ['--controller-manager', '/controller_manager']
    return [
        Node(package='controller_manager', executable='spawner',
             arguments=['joint_state_broadcaster'] + common,
             parameters=[{'use_sim_time': use_sim_time}], condition=condition),
        Node(package='controller_manager', executable='spawner',
             arguments=['mecanum_drive_controller'] + common,
             parameters=[{'use_sim_time': use_sim_time}], condition=condition),
    ]


def cmd_vel_adapter(use_sim_time=False, condition=None):
    """/cmd_vel (Twist) -> /mecanum_drive_controller/reference (TwistStamped)."""
    return Node(package='robot_mecanum_bringup', executable='twist_to_stamped',
                remappings=[('reference', '/mecanum_drive_controller/reference')],
                parameters=[{'use_sim_time': use_sim_time}], condition=condition)
