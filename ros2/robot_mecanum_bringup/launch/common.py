"""Piezas comunes de los launch del robot mecanum."""
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import (
    Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution, PythonExpression)
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from launch_ros.substitutions import FindPackageShare


# mecanum_drive_controller publica el TF odom -> base_footprint en ~/tf_odometry, no en /tf (a diferencia de
# diff_drive_controller). Remapeo para ros2_control_node; en Gazebo va en el plugin del URDF.
TF_ODOM_REMAP = ('/mecanum_drive_controller/tf_odometry', '/tf')

# Pose del RPLIDAR y si lleva debajo la torre con la IMU, que sigue esa pose:
LASER_ARGS = ('laser_x', 'laser_y', 'laser_z', 'laser_yaw', 'torre')


def geometry_args():
    """Argumentos de geometría comunes: semidistancias entre ruedas y pose del RPLIDAR respecto a base_link."""
    return [
        DeclareLaunchArgument('lx', default_value='0.15', description='Semidistancia longitudinal entre ruedas [m]'),
        DeclareLaunchArgument('ly', default_value='0.15', description='Semidistancia lateral entre ruedas [m]'),
        DeclareLaunchArgument('laser_x', default_value='0.0', description='RPLIDAR: x respecto a base_link [m]'),
        DeclareLaunchArgument('laser_y', default_value='0.0', description='RPLIDAR: y respecto a base_link [m]'),
        DeclareLaunchArgument('laser_z', default_value='0.1398', description='RPLIDAR: z respecto a base_link [m]'),
        DeclareLaunchArgument('laser_yaw', default_value='0.0', description='RPLIDAR: giro respecto a base_link [rad]'),
        DeclareLaunchArgument('torre', default_value='true', choices=['true', 'false'],
                              description='Torre con la IMU debajo del RPLIDAR'),
    ]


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
        *[part for name in LASER_ARGS for part in (' ' + name + ':=', LaunchConfiguration(name))],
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


def mode_arg():
    return DeclareLaunchArgument('mode', default_value='ros2_control', choices=['ros2_control', 'autonomo'])


def imu_arg(default):
    """imu:=true: el TF odom -> base_footprint sale de ruedas + IMU (config/ekf_imu.yaml) y no solo de las ruedas."""
    return DeclareLaunchArgument('imu', default_value=default, choices=['true', 'false'],
                                 description='Fusionar la IMU (/imu/data_raw) en la odometría')


def control_nodes(use_sim_time=False):
    """Lo que corre en el ordenador por encima del Due (real o simulado). Solo con mode:=ros2_control."""
    condition = IfCondition(PythonExpression(["'", LaunchConfiguration('mode'), "' == 'ros2_control'"]))
    use_imu = PythonExpression(["'", LaunchConfiguration('mode'), "' == 'ros2_control' and '",
                                LaunchConfiguration('imu'), "' == 'true'"])
    # Con la IMU, el TF de las ruedas se queda en su topic: solo un nodo puede publicar odom -> base_footprint.
    tf_remap = (TF_ODOM_REMAP[0], PythonExpression(["'", TF_ODOM_REMAP[0], "' if '", LaunchConfiguration('imu'),
                                                    "' == 'true' else '", TF_ODOM_REMAP[1], "'"]))
    sim_time = {'use_sim_time': use_sim_time}
    return [
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': robot_description('real')}, sim_time], condition=condition),
        Node(package='controller_manager', executable='ros2_control_node', output='screen',
             parameters=[controllers_file(), sim_time],
             remappings=[('~/robot_description', '/robot_description'), tf_remap], condition=condition),
        Node(package='robot_localization', executable='ekf_node', name='ekf_imu', output='screen',
             parameters=[PathJoinSubstitution([FindPackageShare('robot_mecanum_bringup'), 'config', 'ekf_imu.yaml']),
                         sim_time], condition=IfCondition(use_imu)),
        cmd_vel_adapter(use_sim_time=use_sim_time, condition=condition),
        *spawners(use_sim_time=use_sim_time, condition=condition),
    ]
