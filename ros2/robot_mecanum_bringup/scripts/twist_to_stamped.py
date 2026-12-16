#!/usr/bin/env python3
"""Convierte /cmd_vel (Twist) en la referencia TwistStamped de mecanum_drive_controller.

Así teleop_twist_keyboard, Nav2 o el script de trayectorias funcionan igual con y sin ros2_control.
"""
import rclpy
from geometry_msgs.msg import Twist, TwistStamped
from rclpy.node import Node


class TwistToStamped(Node):
    def __init__(self):
        super().__init__('twist_to_stamped')
        self.frame_id = self.declare_parameter('frame_id', 'base_footprint').value
        self.pub = self.create_publisher(TwistStamped, 'reference', 10)
        self.create_subscription(Twist, 'cmd_vel', self.on_twist, 10)

    def on_twist(self, msg: Twist):
        out = TwistStamped()
        out.header.stamp = self.get_clock().now().to_msg()
        out.header.frame_id = self.frame_id
        out.twist = msg
        self.pub.publish(out)


def main():
    rclpy.init()
    node = TwistToStamped()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == '__main__':
    main()
