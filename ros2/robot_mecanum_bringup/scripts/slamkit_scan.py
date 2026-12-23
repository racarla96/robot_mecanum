#!/usr/bin/env python3
"""Publica en /scan, con el frame del URDF, el LaserScan que da SLAMKit.

El SDK de SLAMTEC (slamware_ros_sdk) publica el scan con su propio frame (slamkit_laser). EasyNav y RViz esperan
/scan en el frame "laser" del robot, que cuelga de base_link y lleva la altura real del lidar.

  scan_slamkit (entrada) -> scan (salida); parámetro frame_id (por defecto laser)
"""
import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import LaserScan


class SlamkitScan(Node):
    def __init__(self):
        super().__init__('slamkit_scan')
        self.frame_id = self.declare_parameter('frame_id', 'laser').value
        self.pub = self.create_publisher(LaserScan, 'scan', 10)
        self.create_subscription(LaserScan, 'scan_slamkit', self.on_scan, qos_profile_sensor_data)

    def on_scan(self, msg):
        msg.header.frame_id = self.frame_id
        self.pub.publish(msg)


def main():
    rclpy.init()
    node = SlamkitScan()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    node.destroy_node()
    rclpy.try_shutdown()


if __name__ == '__main__':
    main()
