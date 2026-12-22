#!/usr/bin/env python3
"""Graba recorridos con SLAMKit y slam_toolbox y los compara entre sí y con puntos medidos en el suelo.

  ros2 run robot_mecanum_bringup comparar_slam grabar --slam slam_toolbox --puntos puntos.csv --salida toolbox_1
  ros2 run robot_mecanum_bringup comparar_slam grabar --slam slamkit --puntos puntos.csv --salida slamkit_1
  ros2 run robot_mecanum_bringup comparar_slam comparar toolbox_1 slamkit_1 [...]

puntos.csv lleva una línea "nombre,x,y" por marca del suelo, en metros y con cualquier origen.

"grabar" se usa con robot.launch.py y slam.launch.py ya en marcha: en cada marca se para el robot y se escribe su
nombre. Guarda la pose del SLAM y la de la odometría en cada marca, el último mapa y un rosbag con todo.
"comparar" imprime las tablas y guarda comparacion.png. Procedimiento completo: docs/comparar_slam.md.
"""
import argparse
import csv
import json
import math
import os
import signal
import subprocess
import sys
import threading
import time

import numpy as np

MAP_TOPIC = {'slam_toolbox': '/map', 'slamkit': '/slamware_map'}
WHEEL_ODOM = '/mecanum_drive_controller/odometry'
BAG_TOPICS = ['/scan', '/tf', '/tf_static', '/cmd_vel', '/wheel_state', '/battery_state', '/imu/data_raw',
              WHEEL_ODOM, '/map', '/slamware_map', '/robot_pose', '/base_pose_ground_truth']
SAMPLES, SAMPLE_PERIOD = 20, 0.05  # poses que se promedian en cada marca
MAX_MOTION = 0.01  # [m]: si la pose se mueve más mientras se promedia, el robot no estaba parado
MAX_AGE = 1.0  # [s]: antigüedad máxima de la pose del SLAM


def read_points(path):
    with open(path, newline='') as f:
        rows = [r for r in csv.reader(f) if r and not r[0].lstrip().startswith('#')]
    points = {name.strip(): (float(x), float(y)) for name, x, y in rows}
    if len(points) != len(rows):
        raise SystemExit(f'{path}: hay nombres repetidos')
    if len(points) < 3:
        raise SystemExit(f'{path}: hacen falta al menos 3 puntos que no estén en línea')
    return points


# ---------------------------------------------------------------- grabar


def record(args):
    import rclpy
    from nav_msgs.msg import OccupancyGrid, Odometry
    from rclpy.executors import ExternalShutdownException
    from rclpy.qos import DurabilityPolicy, QoSProfile, ReliabilityPolicy
    from rclpy.signals import SignalHandlerOptions
    from tf2_ros import Buffer, TransformException, TransformListener

    points = read_points(args.puntos)
    os.makedirs(args.salida)  # falla si ya existe, para no pisar otra pasada

    # Sin los manejadores de señales de rclpy, Ctrl+C llega a este programa y se guarda todo antes de salir.
    rclpy.init(args=['--ros-args', '-p', f'use_sim_time:={str(args.sim).lower()}'],
               signal_handler_options=SignalHandlerOptions.NO)
    node = rclpy.create_node('comparar_slam')
    tf = Buffer()
    TransformListener(tf, node)
    last_map, last_odom = [], [-math.inf]
    # slam_toolbox guarda el último mapa para quien llegue tarde; SLAMKit lo republica periódicamente.
    durability = DurabilityPolicy.TRANSIENT_LOCAL if args.slam == 'slam_toolbox' else DurabilityPolicy.VOLATILE
    node.create_subscription(OccupancyGrid, MAP_TOPIC[args.slam], lambda m: last_map.__setitem__(slice(None), [m]),
                             QoSProfile(depth=1, durability=durability, reliability=ReliabilityPolicy.RELIABLE))
    # El TF de odom no basta: con imu:=true el EKF lo sigue publicando aunque no llegue la odometría de las ruedas.
    node.create_subscription(Odometry, WHEEL_ODOM, lambda _: last_odom.__setitem__(0, time.monotonic()), 10)

    def spin():
        try:
            rclpy.spin(node)
        except ExternalShutdownException:
            pass

    spinner = threading.Thread(target=spin, daemon=True)
    spinner.start()

    def pose(frame):
        t = tf.lookup_transform(frame, 'base_footprint', rclpy.time.Time())
        p, q = t.transform.translation, t.transform.rotation
        age = (node.get_clock().now() - rclpy.time.Time.from_msg(t.header.stamp)).nanoseconds * 1e-9
        return p.x, p.y, math.atan2(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z)), age

    def mark():
        """Pose media en map y en odom, o el motivo por el que no vale."""
        if time.monotonic() - last_odom[0] > MAX_AGE:
            return None, f'no llega {WHEEL_ODOM}: el controlador de las ruedas no está activo'
        samples = {'map': [], 'odom': []}
        for _ in range(SAMPLES):
            for frame, values in samples.items():
                try:
                    values.append(pose(frame))
                except TransformException as e:
                    return None, f'no hay pose de base_footprint en {frame}: {e}'
            time.sleep(SAMPLE_PERIOD)
        if samples['map'][-1][3] > MAX_AGE:
            return None, f'la última pose del SLAM es de hace {samples["map"][-1][3]:.1f} s'
        result = {}
        for frame, values in samples.items():
            v = np.array(values)
            if frame == 'odom' and np.ptp(v[:, :2], axis=0).max() > MAX_MOTION:
                return None, 'el robot no está parado'
            yaw = math.atan2(np.sin(v[:, 2]).mean(), np.cos(v[:, 2]).mean())
            result[frame] = [float(v[:, 0].mean()), float(v[:, 1].mean()), yaw]
        return result, None

    with open(os.path.join(args.salida, 'rosbag.log'), 'w') as log:
        bag = subprocess.Popen(
            ['ros2', 'bag', 'record', '-o', os.path.join(args.salida, 'bag'), '--topics', *BAG_TOPICS],
            stdin=subprocess.DEVNULL, stdout=log, stderr=log, start_new_session=True)
    run = {'slam': args.slam, 'puntero': args.puntero, 'puntos': points, 'marcas': []}

    def save():
        with open(os.path.join(args.salida, 'pasada.json'), 'w') as f:
            json.dump(run, f, indent=1, ensure_ascii=False)

    save()
    print(f'Grabando en {args.salida}. Puntos: {", ".join(points)}.')
    print('Para el robot sobre una marca, escribe su nombre y pulsa Enter. "fin" termina, "borrar" quita la última.')
    try:
        while True:
            name = input('marca> ').strip()
            if name == 'fin':
                break
            if name == 'borrar':
                if run['marcas']:
                    print('  quitada', run['marcas'].pop()['punto'])
                    save()
            elif name not in points:
                print('  no conozco esa marca')
            else:
                result, error = mark()
                if error:
                    print('  NO GUARDADA:', error)
                    continue
                run['marcas'].append({'punto': name, **result})
                save()
                print('  guardada: x {:+.3f} y {:+.3f} giro {:+.1f}°'.format(
                    *result['map'][:2], math.degrees(result['map'][2])))
    except (EOFError, KeyboardInterrupt):
        print()
    finally:
        if last_map:
            m = last_map[0]
            o = m.info.origin
            np.savez_compressed(
                os.path.join(args.salida, 'mapa.npz'), resolution=m.info.resolution,
                origin=[o.position.x, o.position.y, 2 * math.atan2(o.orientation.z, o.orientation.w)],
                data=np.array(m.data, dtype=np.int8).reshape(m.info.height, m.info.width))
        else:
            print(f'AVISO: no ha llegado ningún mapa por {MAP_TOPIC[args.slam]}')
        if bag.poll() is not None:
            print('AVISO: el rosbag se ha parado antes de tiempo (mira rosbag.log); el resto sí se ha guardado')
        else:
            os.killpg(bag.pid, signal.SIGINT)
            bag.wait()
        rclpy.try_shutdown()
        spinner.join()
    print(f'{len(run["marcas"])} marcas guardadas en {args.salida}')


# ---------------------------------------------------------------- comparar


def rigid_fit(src, dst):
    """Giro y traslación 2D (sin escala) que mejor llevan src a dst por mínimos cuadrados: (yaw, t)."""
    a, b = src - src.mean(0), dst - dst.mean(0)
    yaw = math.atan2((a[:, 0] * b[:, 1] - a[:, 1] * b[:, 0]).sum(), (a * b).sum())
    return yaw, dst.mean(0) - rotate(src.mean(0), yaw)


def rotate(p, yaw):
    c, s = math.cos(yaw), math.sin(yaw)
    return p @ np.array([[c, s], [-s, c]])


def load_run(path):
    with open(os.path.join(path, 'pasada.json')) as f:
        run = json.load(f)
    names = [m['punto'] for m in run['marcas']]
    if len(set(names)) < 3:
        raise SystemExit(f'{path}: hacen falta marcas en al menos 3 puntos distintos')
    run['nombre'], run['nombres'] = os.path.basename(os.path.normpath(path)), names
    tape = np.array([run['puntos'][n] for n in names])
    for frame in ('map', 'odom'):
        poses = np.array([m[frame] for m in run['marcas']])
        # El punto que se pone sobre la marca es el puntero, no el centro del robot:
        tip = poses[:, :2] + np.array([rotate(np.array(run['puntero']), yaw) for yaw in poses[:, 2]])
        yaw, t = rigid_fit(tip, tape)
        xy = rotate(tip, yaw) + t
        run[frame] = {'fit': (yaw, t), 'xy': xy, 'error': np.linalg.norm(xy - tape, axis=1)}
        if names[0] == names[-1]:
            turn = poses[-1, 2] - poses[0, 2]
            run[frame]['cierre'] = (float(np.linalg.norm(tip[-1] - tip[0])),
                                    abs(math.degrees(math.atan2(math.sin(turn), math.cos(turn)))))
    map_file = os.path.join(path, 'mapa.npz')
    run['ocupado'] = None
    if os.path.exists(map_file):
        with np.load(map_file) as m:
            row, col = np.nonzero(m['data'] >= 65)
            cells = (np.column_stack([col, row]) + 0.5) * m['resolution']
            cells = rotate(cells, m['origin'][2]) + m['origin'][:2]
        if len(cells):
            yaw, t = run['map']['fit']
            run['ocupado'] = rotate(cells, yaw) + t  # en los ejes de la cinta
    return run


def nearest(a, b):
    """Distancia de cada punto de a al más cercano de b."""
    return np.concatenate([np.sqrt(((chunk[:, None] - b[None]) ** 2).sum(-1).min(1))
                           for chunk in np.array_split(a, len(a) // 500 + 1)])


def compare_pair(a, b):
    """Diferencia media entre las posiciones de los puntos comunes y mediana y p95 entre las paredes de los mapas."""
    def mean_points(run):
        return {n: run['map']['xy'][[k == n for k in run['nombres']]].mean(0) for n in set(run['nombres'])}
    pa, pb = mean_points(a), mean_points(b)
    common = [np.linalg.norm(pa[n] - pb[n]) for n in pa if n in pb]
    text = f'{100 * np.mean(common):6.1f} {100 * np.max(common):7.1f}' if common else f'{"-":>6} {"-":>7}'
    if a['ocupado'] is None or b['ocupado'] is None:
        return text + f' {"-":>9} {"-":>7}'
    d = np.concatenate([nearest(a['ocupado'], b['ocupado']), nearest(b['ocupado'], a['ocupado'])])
    return text + f' {100 * np.median(d):9.1f} {100 * np.percentile(d, 95):7.1f}'


def compare(args):
    runs = [load_run(p) for p in args.pasadas]
    if any(r['puntos'] != runs[0]['puntos'] for r in runs):
        raise SystemExit('Las pasadas no usan las mismas medidas de los puntos')
    width = max(len(r['nombre']) for r in runs)

    print('Error frente a la cinta y cierre (primera y última marca en el mismo punto) [cm]')
    print(f'{"pasada":{width}}  {"SLAM":12} {"medio":>6} {"máximo":>7} {"cierre":>7} {"giro":>6}   | solo odometría: '
          f'{"medio":>6} {"cierre":>7}')
    for r in runs:
        cell = {f: '{:7.1f}'.format(100 * r[f]['cierre'][0]) if 'cierre' in r[f] else f'{"-":>7}'
                for f in ('map', 'odom')}
        turn = '{:5.1f}°'.format(r['map']['cierre'][1]) if 'cierre' in r['map'] else f'{"-":>6}'
        print(f'{r["nombre"]:{width}}  {r["slam"]:12} {100 * r["map"]["error"].mean():6.1f} '
              f'{100 * r["map"]["error"].max():7.1f} {cell["map"]} {turn}   |                 '
              f'{100 * r["odom"]["error"].mean():6.1f} {cell["odom"]}')

    print('\nPor SLAM (media de sus pasadas) [cm]')
    for slam in sorted({r['slam'] for r in runs}):
        errors = [r['map']['error'].mean() for r in runs if r['slam'] == slam]
        print(f'  {slam:12} error medio {100 * np.mean(errors):.1f}  (pasadas: {len(errors)})')

    if len(runs) > 1:
        print('\nParecido entre pasadas [cm]: puntos (medio, máximo) y paredes de los mapas (mediana, 95 %)')
        for i, a in enumerate(runs):
            for b in runs[i + 1:]:
                kind = 'mismo SLAM' if a['slam'] == b['slam'] else 'distinto SLAM'
                print(f'{a["nombre"]:>{width}} - {b["nombre"]:{width}}  {kind:13} {compare_pair(a, b)}')
    plot(runs, args.figura)


def plot(runs, path):
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    fig, ax = plt.subplots(figsize=(10, 8))
    colors = {'slam_toolbox': 'tab:blue', 'slamkit': 'tab:orange'}
    seen = set()
    for r in runs:
        color = colors[r['slam']]
        label = None if r['slam'] in seen else r['slam']
        seen.add(r['slam'])
        if r['ocupado'] is not None:
            ax.scatter(*r['ocupado'].T, s=2, color=color, alpha=0.4, linewidths=0)
        ax.plot(*r['map']['xy'].T, 'o', ms=5, color=color, alpha=0.8, label=label)
    for name, (x, y) in runs[0]['puntos'].items():
        ax.plot(x, y, 'k+', ms=12)
        ax.annotate(name, (x, y), xytext=(7, 7), textcoords='offset points')
    ax.plot([], [], 'k+', ms=12, label='medido con cinta')
    ax.set(aspect='equal', xlabel='x [m]', ylabel='y [m]', title='Mapas y marcas en los ejes de la cinta')
    ax.legend(loc='upper center', bbox_to_anchor=(0.5, -0.08), ncols=3)
    fig.savefig(path, dpi=150, bbox_inches='tight')
    print(f'\nFigura guardada en {path}')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(required=True)
    p = sub.add_parser('grabar', help='grabar una pasada')
    p.add_argument('--slam', required=True, choices=list(MAP_TOPIC))
    p.add_argument('--puntos', required=True, help='CSV con nombre,x,y de las marcas del suelo [m]')
    p.add_argument('--salida', required=True, help='carpeta nueva para esta pasada')
    p.add_argument('--puntero', nargs=2, type=float, default=[0.0, 0.0], metavar=('X', 'Y'),
                   help='punto del robot que se pone sobre la marca, respecto a su centro [m]')
    p.add_argument('--sim', action='store_true', help='usar el reloj del simulador')
    p.set_defaults(func=record)
    p = sub.add_parser('comparar', help='comparar pasadas ya grabadas')
    p.add_argument('pasadas', nargs='+')
    p.add_argument('--figura', default='comparacion.png')
    p.set_defaults(func=compare)
    args = parser.parse_args()
    args.func(args)


if __name__ == '__main__':
    sys.exit(main())
