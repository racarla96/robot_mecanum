#!/usr/bin/env python3
"""Mueve el robot de MVSim con /cmd_vel y compara lo pedido, la odometría y el movimiento real del simulador.

  ros2 launch robot_mecanum_bringup mvsim.launch.py headless:=true
  ros2 run robot_mecanum_bringup prueba_mvsim --ros-args -p use_sim_time:=true

Sirve con mode:=ros2_control y mode:=autonomo: la odometría sale de odom_twist, la que calcula el Due.
Los movimientos son cortos, pero necesitan ~1,5 m libres: usar world:=empty.
"""
import math
import sys

import rclpy
from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from rclpy.node import Node
from sensor_msgs.msg import BatteryState, LaserScan
from std_msgs.msg import Float32MultiArray

CASES = {'avance': (0.2, 0.0, 0.0), 'lateral': (0.0, 0.2, 0.0), 'giro': (0.0, 0.0, 0.5), 'diagonal': (0.15, 0.15, 0.0)}
MOVE, SETTLE, REST = 6.0, 4.0, 4.0  # [s]: movimiento, desde cuándo se mide y pausa sin consignas


def body_velocity(msg):
    """Velocidad en el frame del robot a partir de la pose real (diferencias entre muestras)."""
    p, q = msg.pose.pose.position, msg.pose.pose.orientation
    t = msg.header.stamp.sec + msg.header.stamp.nanosec * 1e-9
    return t, p.x, p.y, math.atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z))


class Prueba(Node):
    def __init__(self):
        super().__init__('prueba_mvsim')
        self.count = dict.fromkeys(('wheel_state', 'odom_twist', 'battery_state', 'scan'), 0)
        self.truth, self.odom, self.wheels = None, None, None
        self.controller_active = False
        self.odom_log = []
        self.cmd = self.create_publisher(Twist, '/cmd_vel', 10)
        self.create_subscription(Odometry, '/base_pose_ground_truth', self.on_truth, 10)
        self.create_subscription(Twist, '/odom_twist', self.on_odom, 10)
        self.create_subscription(Float32MultiArray, '/wheel_state', self.on_wheels, 10)
        self.create_subscription(BatteryState, '/battery_state', lambda m: self.tick('battery_state'), 10)
        # El mecanum_drive_controller solo publica su odometría cuando está activo:
        self.create_subscription(Odometry, '/mecanum_drive_controller/odometry', self.on_controller, 10)
        self.create_subscription(LaserScan, '/scan', lambda m: self.tick('scan'), 10)

    def tick(self, name):
        self.count[name] += 1

    def on_truth(self, msg):
        self.truth = body_velocity(msg)

    def on_odom(self, msg):
        self.tick('odom_twist')
        self.odom = (msg.linear.x, msg.linear.y, msg.angular.z)
        self.odom_log.append(self.odom)

    def on_wheels(self, msg):
        self.tick('wheel_state')
        self.wheels = msg.data[4:]

    def on_controller(self, _):
        self.controller_active = True

    def wait_ready(self):
        """Espera los datos del Due y, con mode:=ros2_control, a que el controlador de las ruedas esté activo."""
        while rclpy.ok() and None in (self.truth, self.odom, self.wheels):
            rclpy.spin_once(self, timeout_sec=0.5)
        self.run(1.0)  # para descubrir todos los nodos
        # twist_to_stamped solo se lanza con mode:=ros2_control.
        if 'twist_to_stamped' in self.get_node_names():
            while rclpy.ok() and not self.controller_active:
                rclpy.spin_once(self, timeout_sec=0.5)

    def now(self):
        return self.get_clock().now().nanoseconds * 1e-9

    def run(self, seconds, cmd=None):
        """Gira el nodo 'seconds' de tiempo simulado mandando cmd a 20 Hz; devuelve la odometría recibida."""
        self.odom_log, last = [], -1.0
        end = self.now() + seconds
        while self.now() < end:
            if cmd and self.now() - last >= 0.05:
                last = self.now()
                twist = Twist()
                twist.linear.x, twist.linear.y, twist.angular.z = cmd
                self.cmd.publish(twist)
            rclpy.spin_once(self, timeout_sec=0.05)
        return self.odom_log

    def case(self, name, cmd):
        self.run(SETTLE, cmd)
        t0, x0, y0, a0 = self.truth
        odom = self.run(MOVE - SETTLE, cmd)
        t1, x1, y1, a1 = self.truth
        dt, da = t1 - t0, math.atan2(math.sin(a1 - a0), math.cos(a1 - a0))
        # Desplazamiento en el frame del robot a mitad del giro:
        c, s, k = math.cos(a0 + da / 2), math.sin(a0 + da / 2), 1 / dt
        real = (k * (c * (x1 - x0) + s * (y1 - y0)), k * (-s * (x1 - x0) + c * (y1 - y0)), k * da)
        mean = [sum(o[i] for o in odom) / len(odom) for i in range(3)]
        self.run(REST)
        stopped = max(abs(w) for w in self.wheels) < 0.06  # un pulso de encoder por ciclo
        ok = stopped and all(abs(r - v) < 0.03 for r, v in zip(real, cmd)) and \
            all(abs(o - r) < 0.02 for o, r in zip(mean, real))
        print('{} {:9s} pedido {:+.2f} {:+.2f} {:+.2f} | real {:+.3f} {:+.3f} {:+.3f} | odometría {:+.3f} {:+.3f} '
              '{:+.3f}{}'.format('OK ' if ok else 'MAL', name, *cmd, *real, *mean, '' if stopped else ' | NO PARA'),
              flush=True)
        return ok


def main():
    rclpy.init()
    node = Prueba()
    node.wait_ready()
    node.count = dict.fromkeys(node.count, 0)
    start = node.now()
    ok = all([node.case(name, cmd) for name, cmd in CASES.items()])
    elapsed = node.now() - start
    print('Frecuencias [Hz]: ' + ', '.join(f'{k} {v / elapsed:.1f}' for k, v in node.count.items()))
    node.destroy_node()
    rclpy.try_shutdown()
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
