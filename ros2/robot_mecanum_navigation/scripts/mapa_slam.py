#!/usr/bin/env python3
"""Pasa el mapa de un SLAM en marcha a EasyNav, dejando que el planificador entre en lo desconocido.

El A* de EasyNav no cruza celdas desconocidas, y al empezar a mapear casi todo lo es: el robot no se movería. Aquí
las celdas desconocidas (-1) pasan a ser transitables con un coste, así que se prefiere lo ya visto pero se puede
explorar. Si detrás había un obstáculo, el lidar lo marca al acercarse y EasyNav replanifica.

  mapa (OccupancyGrid, entrada) -> mapa_easynav (OccupancyGrid, salida)
  parámetro coste_desconocido: 0-100 (por defecto 10); -1 para no tocar el mapa
"""
import array

import numpy as np
import rclpy
from nav_msgs.msg import OccupancyGrid
from rclpy.node import Node
from rclpy.qos import DurabilityPolicy, QoSProfile


class MapaSlam(Node):
    def __init__(self):
        super().__init__('mapa_slam')
        self.coste = self.declare_parameter('coste_desconocido', 10).value
        latched = QoSProfile(depth=1, durability=DurabilityPolicy.TRANSIENT_LOCAL)
        self.pub = self.create_publisher(OccupancyGrid, 'mapa_easynav', latched)
        # Volatile en la entrada: vale para cualquier SLAM, publique el mapa como latched o no (lo repiten solos).
        self.create_subscription(OccupancyGrid, 'mapa', self.on_map, QoSProfile(depth=1))

    def on_map(self, msg):
        data = np.asarray(msg.data, dtype=np.int8)
        msg.data = array.array('b', np.where(data < 0, self.coste, data).astype(np.int8).tobytes())
        self.pub.publish(msg)


def main():
    rclpy.init()
    node = MapaSlam()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    node.destroy_node()
    rclpy.try_shutdown()


if __name__ == '__main__':
    main()
