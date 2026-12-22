#!/usr/bin/env python3
"""Manda a EasyNav una secuencia de objetivos y resume cómo ha ido cada uno.

  ros2 run robot_mecanum_navigation prueba_navegacion --ros-args -p use_sim_time:=true
  ros2 run robot_mecanum_navigation prueba_navegacion --ros-args -p objetivos:="[2.5,0.0,0.0, 2.5,-1.0,1.57]"

objetivos: lista plana x, y, yaw (frame map). Por defecto, un recorrido por la sala de Gazebo (worlds/sala.sdf) que
incluye un tramo en lateral puro y otro en diagonal manteniendo la orientación.

Para cada objetivo informa del resultado (FINISHED/FAILED/timeout), el tiempo, el error final (pose de map ->
base_footprint) y la velocidad lateral máxima mandada (|linear.y| en /mecanum_drive_controller/reference), que
muestra si EasyNav aprovecha el movimiento omnidireccional. Con csv:=<ruta> guarda la trayectoria.
"""
import math

import rclpy
from easynav_interfaces.msg import NavigationControl
from geometry_msgs.msg import PoseStamped, TwistStamped
from rclpy.node import Node
from rclpy.time import Time
from tf2_ros import Buffer, TransformListener

DEFAULT = [
    0.0, -1.5, 0.0,     # lateral puro a la derecha (misma orientación)
    -0.8, -0.3, 0.0,    # diagonal entre la caja y la columna
    2.5, -0.5, 0.0,     # al otro lado del tabique (lo rodea por abajo)
    3.0, 2.0, 1.57,     # rincón noreste, mirando al norte
    -3.0, 2.0, 3.14,    # vuelta al lado oeste rodeando otra vez el tabique
    0.0, 0.0, 0.0,      # al origen
]


def yaw_de(q):
    return math.atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z))


def ang(a):
    return math.atan2(math.sin(a), math.cos(a))


class Prueba(Node):
    def __init__(self):
        super().__init__('prueba_navegacion')
        self.declare_parameter('objetivos', DEFAULT)
        self.declare_parameter('timeout', 90.0)
        self.declare_parameter('csv', '')
        v = list(self.get_parameter('objetivos').value)
        self.objetivos = [v[i:i + 3] for i in range(0, len(v) - 2, 3)]
        self.timeout = self.get_parameter('timeout').value
        csv = self.get_parameter('csv').value
        self.csv = open(csv, 'w') if csv else None
        if self.csv:
            self.csv.write('t,objetivo,x,y,yaw,vx,vy,wz\n')

        self.tf = Buffer()
        TransformListener(self.tf, self)
        self.goal_pub = self.create_publisher(PoseStamped, '/goal_pose', 10)
        self.create_subscription(NavigationControl, '/easynav_control', self.on_control, 100)
        self.create_subscription(TwistStamped, '/mecanum_drive_controller/reference', self.on_cmd, 10)
        self.cmd = TwistStamped()
        self.i = -1
        self.resultados = []
        self.create_timer(0.1, self.tick)
        self.inicio = None
        self.estado = None

    def pose(self):
        try:
            t = self.tf.lookup_transform('map', 'base_footprint', Time())
        except Exception:  # noqa: BLE001
            return None
        return t.transform.translation.x, t.transform.translation.y, yaw_de(t.transform.rotation)

    def on_control(self, msg):
        if self.i >= 0 and self.estado is None and msg.type in (NavigationControl.FINISHED, NavigationControl.FAILED):
            self.estado = 'FINISHED' if msg.type == NavigationControl.FINISHED else 'FAILED: ' + msg.status_message

    def on_cmd(self, msg):
        self.cmd = msg
        if self.i >= 0 and self.estado is None:
            self.max_vy = max(self.max_vy, abs(msg.twist.linear.y))
            self.max_v = max(self.max_v, math.hypot(msg.twist.linear.x, msg.twist.linear.y))

    def siguiente(self):
        self.i += 1
        if self.i >= len(self.objetivos):
            self.resumen()
            raise SystemExit
        x, y, yaw = self.objetivos[self.i]
        g = PoseStamped()
        g.header.frame_id = 'map'
        g.header.stamp = self.get_clock().now().to_msg()
        g.pose.position.x, g.pose.position.y = float(x), float(y)
        g.pose.orientation.z, g.pose.orientation.w = math.sin(yaw / 2), math.cos(yaw / 2)
        self.goal_pub.publish(g)
        self.inicio = self.get_clock().now()
        self.estado = None
        self.max_vy = 0.0
        self.max_v = 0.0
        self.get_logger().info(f'Objetivo {self.i + 1}/{len(self.objetivos)}: x={x:.2f} y={y:.2f} yaw={yaw:.2f}')

    def tick(self):
        p = self.pose()
        if p is None:
            return
        if self.i < 0:
            if self.goal_pub.get_subscription_count() == 0:
                return
            self.siguiente()
            return
        t = (self.get_clock().now() - self.inicio).nanoseconds * 1e-9
        if self.csv:
            c = self.cmd.twist
            self.csv.write(f'{t:.2f},{self.i},{p[0]:.3f},{p[1]:.3f},{p[2]:.3f},'
                           f'{c.linear.x:.3f},{c.linear.y:.3f},{c.angular.z:.3f}\n')
        if self.estado is None and t > self.timeout:
            self.estado = 'timeout'
        if self.estado is None:
            return
        x, y, yaw = self.objetivos[self.i]
        r = (self.i + 1, self.estado, t, math.hypot(p[0] - x, p[1] - y), abs(ang(p[2] - yaw)), self.max_vy, self.max_v)
        self.resultados.append(r)
        self.get_logger().info('  {1} en {2:.1f} s, error {3:.3f} m / {4:.3f} rad, |vy| máx {5:.2f} m/s'.format(*r))
        self.siguiente()

    def resumen(self):
        print('\n| # | Resultado | Tiempo [s] | Error pos. [m] | Error yaw [rad] | max abs(vy) [m/s] | max v [m/s] |')
        print('|---|---|---|---|---|---|---|')
        for r in self.resultados:
            print('| {} | {} | {:.1f} | {:.3f} | {:.3f} | {:.2f} | {:.2f} |'.format(*r))
        if self.csv:
            self.csv.close()


def main():
    rclpy.init()
    n = Prueba()
    try:
        rclpy.spin(n)
    except SystemExit:
        pass
    n.destroy_node()
    rclpy.try_shutdown()


if __name__ == '__main__':
    main()
