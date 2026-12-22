#!/usr/bin/env python3
"""Compara la odometría de las ruedas y la fusionada con la IMU con la pose real de MVSim, en un recorrido brusco.

  ros2 launch robot_mecanum_bringup mvsim.launch.py headless:=true
  ros2 run robot_mecanum_bringup prueba_imu --ros-args -p use_sim_time:=true

Necesita ~2 m libres: usar world:=empty. Los cambios de giro bruscos hacen patinar las ruedas, que es cuando ayuda la IMU.
"""
import math
import sys

import rclpy
from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from rclpy.node import Node

TOPICS = {'real': '/base_pose_ground_truth', 'ruedas': '/mecanum_drive_controller/odometry',
          'ruedas + IMU': '/odometry/filtered'}
# (vx, vy, wz, segundos): adelante, lateral y atrás con giros a los dos lados.
LEGS = [(0.4, 0.0, 2.0, 2.0), (0.0, 0.4, -2.0, 2.0), (-0.4, 0.0, 2.5, 2.0), (0.0, -0.4, 2.5, 2.0),
        (0.3, 0.3, -2.0, 2.0), (0.0, 0.0, 2.5, 3.0)]
LAPS = 3


def pose(msg):
    p, q = msg.pose.pose.position, msg.pose.pose.orientation
    return p.x, p.y, math.atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z))


def relative(a, b):
    """Pose b vista desde a."""
    c, s, dx, dy = math.cos(a[2]), math.sin(a[2]), b[0] - a[0], b[1] - a[1]
    return c * dx + s * dy, -s * dx + c * dy, math.remainder(b[2] - a[2], 2 * math.pi)


def main():
    rclpy.init()
    node = Node('prueba_imu')
    last = {}
    for name, topic in TOPICS.items():
        node.create_subscription(Odometry, topic, lambda m, n=name: last.__setitem__(n, pose(m)), 10)
    cmd = node.create_publisher(Twist, '/cmd_vel', 10)

    def drive(vx, vy, wz, seconds):
        end = node.get_clock().now().nanoseconds + seconds * 1e9
        while node.get_clock().now().nanoseconds < end:
            twist = Twist()
            twist.linear.x, twist.linear.y, twist.angular.z = vx, vy, wz
            cmd.publish(twist)
            rclpy.spin_once(node, timeout_sec=0.05)

    waited = 0
    while len(last) < len(TOPICS):
        rclpy.spin_once(node, timeout_sec=0.5)
        waited += 1
        if waited > 200:
            print('Sin datos de: ' + ', '.join(set(TOPICS) - set(last)))
            return 1
    drive(0.0, 0.0, 0.0, 2.0)
    start = dict(last)
    for _ in range(LAPS):
        for leg in LEGS:
            drive(*leg)
    drive(0.0, 0.0, 0.0, 3.0)

    travel = {name: relative(start[name], last[name]) for name in TOPICS}
    errors = {}
    for name in list(TOPICS)[1:]:
        ex, ey, eyaw = relative(travel['real'], travel[name])
        errors[name] = (math.hypot(ex, ey), abs(math.degrees(eyaw)))
        print('{:13s} error final: {:.3f} m, {:.2f} grados'.format(name, *errors[name]), flush=True)
    node.destroy_node()
    rclpy.try_shutdown()
    return 0 if errors['ruedas + IMU'][1] < 2.0 else 1


if __name__ == '__main__':
    sys.exit(main())
