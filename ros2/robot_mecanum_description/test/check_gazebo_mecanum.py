#!/usr/bin/env python3
"""Comprueba en Gazebo (gz sim 8, sin ROS) que la fricción mecanum del URDF da la cinemática esperada.

Convierte el URDF a SDF, fija la velocidad de cada rueda con JointController según la cinemática inversa
y compara la pose tras 3 s con la ideal. Necesita los módulos de Python gz.sim8 y gz.math7 y el comando gz.

Uso:
  xacro urdf/robot_mecanum.urdf.xacro hardware:=gazebo > /tmp/rm.urdf
  python3 test/check_gazebo_mecanum.py /tmp/rm.urdf

Resultado de referencia (dic. 2026, gz sim 8, DART): avance, lateral, giro y diagonal con error < 1 %.
"""
import math
import re
import subprocess
import sys
import tempfile

import gz.math7  # noqa: F401  (registra Pose3d para pybind11)
from gz.sim8 import Link, Model, TestFixture, World, world_entity

R, LX, LY, T = 0.05, 0.15, 0.15, 3.0
CASES = {'avance': (0.2, 0, 0), 'lateral': (0, 0.2, 0), 'giro': (0, 0, 0.5), 'diagonal': (0.15, 0.15, 0)}


def wheel_speeds(vx, vy, wz):
    L = LX + LY
    return [(vx - vy - L * wz) / R, (vx + vy + L * wz) / R, (vx + vy - L * wz) / R, (vx - vy + L * wz) / R]


def world_for(model, w):
    plugins = ''.join(
        f"<plugin filename='gz-sim-joint-controller-system' name='gz::sim::systems::JointController'>"
        f"<joint_name>{j}_wheel_joint</joint_name><initial_velocity>{v}</initial_velocity></plugin>"
        for j, v in zip(['fl', 'fr', 'rl', 'rr'], w))
    return f"""<?xml version='1.0'?><sdf version='1.10'><world name='w'>
<physics type='ignored'><max_step_size>0.001</max_step_size><real_time_factor>0</real_time_factor></physics>
<plugin filename='gz-sim-physics-system' name='gz::sim::systems::Physics'/>
<model name='ground'><static>true</static><link name='l'><collision name='c'><geometry><plane><normal>0 0 1</normal>
<size>50 50</size></plane></geometry><surface><friction><ode><mu>1</mu><mu2>1</mu2></ode></friction></surface>
</collision></link></model>
{model.replace('</model>', plugins + '</model>')}
</world></sdf>"""


def main(urdf):
    sdf = subprocess.run(['gz', 'sdf', '-p', urdf], check=True, capture_output=True, text=True).stdout
    model = sdf[sdf.index('<model'):sdf.index('</model>') + len('</model>')]
    model = re.sub(r'<plugin[^>]*gz_ros2_control.*?</plugin>', '', model, flags=re.S)
    ok = True
    for name, (vx, vy, wz) in CASES.items():
        with tempfile.NamedTemporaryFile('w', suffix='.sdf', delete=False) as f:
            f.write(world_for(model, wheel_speeds(vx, vy, wz)))
        fx = TestFixture(f.name)
        pose = {}

        def post(info, ecm):
            m = Model(World(world_entity(ecm)).model_by_name(ecm, 'robot_mecanum'))
            p = Link(m.canonical_link(ecm)).world_pose(ecm)
            pose['p'] = (p.pos().x(), p.pos().y(), p.rot().yaw())

        fx.on_post_update(post)
        fx.finalize()
        fx.server().run(True, int(T / 0.001), False)
        x, y, th = pose['p']
        ideal = (vx * T, vy * T, wz * T)
        err = math.dist((x, y, th), ideal)
        good = err < 0.05
        ok &= good
        print(f"{'OK ' if good else 'MAL'} {name:9s} x={x:+.3f} y={y:+.3f} yaw={th:+.3f}  "
              f"ideal x={ideal[0]:+.3f} y={ideal[1]:+.3f} yaw={ideal[2]:+.3f}")
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1]))
