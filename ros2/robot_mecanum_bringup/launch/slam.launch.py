"""SLAM con el RPLIDAR C1. Se lanza junto a robot.launch.py (modo ros2_control) o gazebo.launch.py.

  slam:=slam_toolbox (por defecto)  driver rplidar_ros + slam_toolbox (online async). Libre, sin licencia.
  slam:=slamkit                     SLAMKit de SLAMTEC (repo tamiya_slamkit): el lidar lo lee slamwared en el
                                    contenedor slamkit_core; aquí se levanta el bridge de odometría, el SDK, el
                                    nodo que publica map -> odom y el que pasa su scan a /scan.

Argumentos:
  lidar:=true          arrancar el driver del RPLIDAR (solo slam_toolbox; false en Gazebo, que ya publica /scan)
  lidar_port:=/dev/rplidar   puerto del C1 (regla udev de tamiya_slamkit, o /dev/serial/by-id/...)
  use_sim_time:=false  true con Gazebo
  rviz:=false          abrir RViz con el mapa, el scan y el robot

En los dos casos el resultado es el mismo árbol de TF (REP 105): map -> odom -> base_footprint -> base_link -> laser,
con el mapa en /map (slam_toolbox) o /slamware_map (SLAMKit). Necesita la odometría del mecanum_drive_controller
(TF odom -> base_footprint), que solo existe en robot.launch.py mode:=ros2_control y en gazebo.launch.py.
"""
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, GroupAction, IncludeLaunchDescription, TimerAction
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution, PythonExpression
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

ODOM_TOPIC = '/mecanum_drive_controller/odometry'


def slam_toolbox_actions(use_sim_time):
    bringup = FindPackageShare('robot_mecanum_bringup')
    lidar = Node(
        package='rplidar_ros', executable='rplidar_node', name='rplidar_node', output='screen',
        parameters=[{
            'channel_type': 'serial',
            'serial_port': LaunchConfiguration('lidar_port'),
            'serial_baudrate': 460800,  # C1
            'frame_id': 'laser',
            'inverted': False,
            'angle_compensate': True,
            'scan_mode': 'Standard',
        }],
        condition=IfCondition(LaunchConfiguration('lidar')))
    slam = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([FindPackageShare('slam_toolbox'), 'launch', 'online_async_launch.py'])),
        launch_arguments={
            'slam_params_file': PathJoinSubstitution([bringup, 'config', 'slam_toolbox.yaml']),
            'use_sim_time': use_sim_time,
            'autostart': 'true',
        }.items())
    return [lidar, slam]


def slamkit_actions(use_sim_time):
    # Bridge de odometría (tamiya_slamkit): entrega la odometría acumulada a slamwared por TCP 9310.
    # SLAMKit pide > 20 Hz; el mecanum_drive_controller publica a 40 Hz.
    bridge = Node(
        package='slamware_ros2_bridge', executable='slamware_ros2_bridge_node', name='slamware_ros_bridge_node',
        output='screen',
        parameters=[{
            'odometry_sub_topic': ODOM_TOPIC,
            'is_accumulated_odometry': True,
            'scan_sub_topic': '',
            # Velocidad que manda slamwared (move_to...). No se conecta a /cmd_vel a propósito.
            'velocity_pub_topic': '/slamware/cmd_vel',
            'use_sim_time': use_sim_time,
        }])
    # SDK de SLAMTEC. Sus TF van con nombres slamkit_* para no chocar con los del robot; el mapa sí en "map".
    sdk = Node(
        package='slamware_ros_sdk', executable='slamware_ros_sdk_server_node', name='slamware_ros_sdk_server_node',
        output='both',
        parameters=[{
            'ip_address': LaunchConfiguration('slamware_ip'),
            'angle_compensate': True,
            'fixed_odom_map_tf': True,
            'raw_ladar_data': False,
            'map_frame': 'map',
            'robot_frame': 'slamkit_base',
            'odom_frame': 'slamkit_odom',
            'laser_frame': 'slamkit_laser',
            'robot_pose_frame': 'slamkit_robot_pose',
            'robot_pose_topic': '/robot_pose',
            'odometry_pub_period': 0.05,
            'robot_pose_pub_period': 0.05,
            'scan_pub_period': 0.1,
            'map_pub_period': 0.2,
            'path_pub_period': 0.1,
            'imu_raw_data_period': 0.1,
            'virtual_walls_pub_period': 1.0,
            'virtual_tracks_pub_period': 1.0,
            'basic_sensors_values_pub_period': 1.0,
            # El SDK reenvía a slamwared lo que llegue aquí; fuera de /cmd_vel para no duplicar la teleoperación.
            'vel_control_topic': '/slamware/vel_control',
            'ladar_data_clockwise': True,
            'pub_accumulate_odometry': False,
            # El SDK toma los nombres de topic de parámetros (absolutos): un remapping de 'map' no tiene efecto.
            'map_topic': '/slamware_map',
        }])
    # El scan de SLAMKit, en /scan y en el frame del URDF, para EasyNav y RViz.
    scan = Node(
        package='robot_mecanum_bringup', executable='slamkit_scan', output='screen',
        parameters=[{'use_sim_time': use_sim_time}],
        remappings=[('scan_slamkit', '/slamware_ros_sdk_server_node/scan'), ('scan', '/scan')])
    map_to_odom = Node(
        package='robot_mecanum_bringup', executable='slamkit_map_to_odom', output='screen',
        parameters=[{'use_sim_time': use_sim_time}],
        remappings=[('robot_pose', '/robot_pose')])
    # slamwared tarda unos segundos en abrir el 1445 tras ver el bridge; el SDK reintenta solo.
    return [bridge, map_to_odom, scan, TimerAction(period=3.0, actions=[sdk])]


def generate_launch_description():
    use_sim_time = LaunchConfiguration('use_sim_time')
    slam = LaunchConfiguration('slam')
    is_toolbox = IfCondition(PythonExpression(["'", slam, "' == 'slam_toolbox'"]))
    is_slamkit = IfCondition(PythonExpression(["'", slam, "' == 'slamkit'"]))

    return LaunchDescription([
        DeclareLaunchArgument('slam', default_value='slam_toolbox', choices=['slam_toolbox', 'slamkit']),
        DeclareLaunchArgument('lidar', default_value='true'),
        DeclareLaunchArgument('lidar_port', default_value='/dev/rplidar'),
        DeclareLaunchArgument('slamware_ip', default_value='127.0.0.1'),
        DeclareLaunchArgument('use_sim_time', default_value='false'),
        DeclareLaunchArgument('rviz', default_value='false'),
        GroupAction(slam_toolbox_actions(use_sim_time), condition=is_toolbox),
        GroupAction(slamkit_actions(use_sim_time), condition=is_slamkit),
        Node(package='rviz2', executable='rviz2', name='rviz2',
             arguments=['-d', PathJoinSubstitution([FindPackageShare('robot_mecanum_bringup'), 'rviz', 'slam.rviz'])],
             parameters=[{'use_sim_time': use_sim_time}],
             condition=IfCondition(LaunchConfiguration('rviz'))),
    ])
