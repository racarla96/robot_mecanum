#!/usr/bin/env python3
"""Publica el TF map -> odom a partir de la pose de SLAMKit.

SLAMKit (slamware_ros_sdk) da la pose del robot en su mapa (/robot_pose), pero publica sus propios TF
(odom -> base_link, map -> laser...) que chocarían con los del robot (odom -> base_footprint del
mecanum_drive_controller y base_link -> laser del URDF). Por eso slam.launch.py le cambia los nombres de frame
(slamkit_*) y este nodo une los dos árboles a la manera de REP 105:

    T_map_odom = T_map_base(SLAMKit) * inv(T_odom_base(odometría))

Todo en 2D (x, y, yaw): el robot va por el suelo.
"""
import math

import rclpy
from geometry_msgs.msg import PoseStamped, TransformStamped
from rclpy.duration import Duration
from rclpy.node import Node
from rclpy.time import Time
from tf2_ros import Buffer, TransformBroadcaster, TransformException, TransformListener


def yaw_of(q):
    return math.atan2(2.0 * (q.w * q.z + q.x * q.y), 1.0 - 2.0 * (q.y * q.y + q.z * q.z))


def compose_map_odom(map_base, odom_base):
    """map_base, odom_base: (x, y, yaw). Devuelve map_odom = map_base * inv(odom_base)."""
    xm, ym, thm = map_base
    xo, yo, tho = odom_base
    th = thm - tho
    c, s = math.cos(th), math.sin(th)
    return xm - (c * xo - s * yo), ym - (s * xo + c * yo), math.atan2(math.sin(th), math.cos(th))


class SlamkitMapToOdom(Node):
    def __init__(self):
        super().__init__('slamkit_map_to_odom')
        self.map_frame = self.declare_parameter('map_frame', 'map').value
        self.odom_frame = self.declare_parameter('odom_frame', 'odom').value
        self.base_frame = self.declare_parameter('base_frame', 'base_footprint').value
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)
        self.tf_pub = TransformBroadcaster(self)
        self.create_subscription(PoseStamped, 'robot_pose', self.on_pose, 10)
        self.warned = False

    def on_pose(self, msg):
        try:
            t = self.tf_buffer.lookup_transform(self.odom_frame, self.base_frame, Time(),
                                                timeout=Duration(seconds=0.0))
        except TransformException as e:
            if not self.warned:
                self.get_logger().warn(f'Sin TF {self.odom_frame} -> {self.base_frame} todavía: {e}')
                self.warned = True
            return
        p = msg.pose
        odom_base = (t.transform.translation.x, t.transform.translation.y, yaw_of(t.transform.rotation))
        x, y, th = compose_map_odom((p.position.x, p.position.y, yaw_of(p.orientation)), odom_base)

        out = TransformStamped()
        out.header.stamp = self.get_clock().now().to_msg()
        out.header.frame_id = self.map_frame
        out.child_frame_id = self.odom_frame
        out.transform.translation.x = x
        out.transform.translation.y = y
        out.transform.rotation.z = math.sin(th / 2.0)
        out.transform.rotation.w = math.cos(th / 2.0)
        self.tf_pub.sendTransform(out)


def main():
    rclpy.init()
    node = SlamkitMapToOdom()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == '__main__':
    main()
