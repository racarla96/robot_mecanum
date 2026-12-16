#!/usr/bin/env python3
"""Simula el Arduino Due tal como lo ve el PC a través de ros2serial, sin hardware.

Escucha wheel_cmd y cmd_vel y publica wheel_state, odom_twist y battery_state con las mismas
convenciones que firmware/due_ros2serial. Cada rueda se modela como un primer orden (tau = 80 ms).
Sirve para probar robot.launch.py y el hardware interface sin robot.
"""
import math

import rclpy
from geometry_msgs.msg import Twist
from rclpy.node import Node
from sensor_msgs.msg import BatteryState
from std_msgs.msg import Float32MultiArray

T = 0.025
TAU = 0.08
MAX_W = 16.0
TIMEOUT = 0.5


class FakeDue(Node):
    def __init__(self):
        super().__init__('fake_due')
        self.r = self.declare_parameter('wheel_radius', 0.05).value
        self.l = self.declare_parameter('lx', 0.15).value + self.declare_parameter('ly', 0.15).value
        self.ref = [0.0] * 4
        self.vel = [0.0] * 4
        self.pos = [0.0] * 4
        self.last_cmd = None
        self.k = 0
        self.create_subscription(Float32MultiArray, 'wheel_cmd', self.on_wheel_cmd, 10)
        self.create_subscription(Twist, 'cmd_vel', self.on_cmd_vel, 10)
        self.state_pub = self.create_publisher(Float32MultiArray, 'wheel_state', 10)
        self.odom_pub = self.create_publisher(Twist, 'odom_twist', 10)
        self.batt_pub = self.create_publisher(BatteryState, 'battery_state', 10)
        self.create_timer(T, self.step)

    def _set(self, w):
        m = max(abs(x) for x in w)
        k = MAX_W / m if m > MAX_W else 1.0
        self.ref = [x * k for x in w]
        self.last_cmd = self.get_clock().now()

    def on_wheel_cmd(self, msg):
        if len(msg.data) >= 4:
            self._set(list(msg.data[:4]))

    def on_cmd_vel(self, msg):
        vx, vy, wz, r, l = msg.linear.x, msg.linear.y, msg.angular.z, self.r, self.l
        self._set([(vx - vy - l * wz) / r, (vx + vy + l * wz) / r,
                   (vx + vy - l * wz) / r, (vx - vy + l * wz) / r])

    def step(self):
        if self.last_cmd and (self.get_clock().now() - self.last_cmd).nanoseconds * 1e-9 > TIMEOUT:
            self.ref = [0.0] * 4
            self.last_cmd = None
        a = math.exp(-T / TAU)
        for i in range(4):
            self.vel[i] = a * self.vel[i] + (1 - a) * self.ref[i]
            self.pos[i] += self.vel[i] * T
        self.state_pub.publish(Float32MultiArray(data=[float(x) for x in self.pos + self.vel]))
        self.k += 1
        if self.k % 2 == 0:
            w, r, l = self.vel, self.r, self.l
            t = Twist()
            t.linear.x = (w[0] + w[1] + w[2] + w[3]) * r / 4
            t.linear.y = (-w[0] + w[1] + w[2] - w[3]) * r / 4
            t.angular.z = (-w[0] + w[1] - w[2] + w[3]) * r / (4 * l)
            self.odom_pub.publish(t)
        if self.k % 40 == 0:
            b = BatteryState(voltage=11.4, current=-0.8, percentage=0.7, present=True,
                             power_supply_technology=BatteryState.POWER_SUPPLY_TECHNOLOGY_LIPO)
            b.cell_voltage = [3.8] * 3
            self.batt_pub.publish(b)


def main():
    rclpy.init()
    node = FakeDue()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()


if __name__ == '__main__':
    main()
