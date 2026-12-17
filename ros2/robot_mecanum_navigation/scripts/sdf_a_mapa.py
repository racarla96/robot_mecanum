#!/usr/bin/env python3
"""Genera un mapa de ocupación (PGM + YAML, formato map_server) a partir de un mundo SDF de Gazebo.

Rasteriza las cajas (<box>) de colisión de los modelos estáticos que cortan la altura del lidar. Sirve para tener
en simulación el mismo mapa que el mundo, sin pasar antes por SLAM.

  sdf_a_mapa.py ../robot_mecanum_bringup/worlds/sala.sdf maps/sala --resolucion 0.05 --altura 0.15
"""
import argparse
import math
import os
import xml.etree.ElementTree as ET


def pose(elem):
    p = elem.find('pose') if elem is not None else None
    if p is None or not p.text:
        return (0.0, 0.0, 0.0, 0.0)
    v = [float(x) for x in p.text.split()]
    return (v[0], v[1], v[2], v[5])  # x, y, z, yaw


def componer(a, b):
    xa, ya, za, ta = a
    xb, yb, zb, tb = b
    c, s = math.cos(ta), math.sin(ta)
    return (xa + c * xb - s * yb, ya + s * xb + c * yb, za + zb, ta + tb)


def cajas(sdf_path, altura):
    """Rectángulos (centro x, y, yaw, largo, ancho) de las colisiones de caja de modelos estáticos."""
    world = ET.parse(sdf_path).getroot().find('world')
    out = []
    for model in world.findall('model'):
        static = model.find('static')
        if static is None or static.text.strip() != 'true':
            continue
        mp = pose(model)
        for link in model.findall('link'):
            lp = componer(mp, pose(link))
            for col in link.findall('collision'):
                box = col.find('geometry/box/size')
                if box is None:
                    continue
                sx, sy, sz = (float(v) for v in box.text.split())
                x, y, z, yaw = componer(lp, pose(col))
                if z - sz / 2 <= altura <= z + sz / 2:
                    out.append((x, y, yaw, sx, sy))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('sdf')
    ap.add_argument('salida', help='ruta sin extensión: escribe <salida>.pgm y <salida>.yaml')
    ap.add_argument('--resolucion', type=float, default=0.05)
    ap.add_argument('--altura', type=float, default=0.15, help='altura del corte (la del lidar) [m]')
    ap.add_argument('--margen', type=float, default=0.5, help='borde libre alrededor de los obstáculos [m]')
    a = ap.parse_args()

    rects = cajas(a.sdf, a.altura)
    if not rects:
        raise SystemExit('No hay cajas estáticas a esa altura en ' + a.sdf)

    def esquinas(r):
        x, y, yaw, sx, sy = r
        c, s = math.cos(yaw), math.sin(yaw)
        return [(x + c * dx - s * dy, y + s * dx + c * dy)
                for dx, dy in ((sx / 2, sy / 2), (-sx / 2, sy / 2), (-sx / 2, -sy / 2), (sx / 2, -sy / 2))]

    pts = [p for r in rects for p in esquinas(r)]
    x0 = min(p[0] for p in pts) - a.margen
    y0 = min(p[1] for p in pts) - a.margen
    ancho = int(math.ceil((max(p[0] for p in pts) + a.margen - x0) / a.resolucion))
    alto = int(math.ceil((max(p[1] for p in pts) + a.margen - y0) / a.resolucion))

    LIBRE, OCUPADO = 254, 0
    img = [[LIBRE] * ancho for _ in range(alto)]
    for x, y, yaw, sx, sy in rects:
        c, s = math.cos(yaw), math.sin(yaw)
        for fila in range(alto):
            cy = y0 + (fila + 0.5) * a.resolucion
            for col in range(ancho):
                cx = x0 + (col + 0.5) * a.resolucion
                dx, dy = cx - x, cy - y
                if abs(c * dx + s * dy) <= sx / 2 and abs(-s * dx + c * dy) <= sy / 2:
                    img[alto - 1 - fila][col] = OCUPADO  # la fila 0 del PGM es el borde superior (y máxima)

    os.makedirs(os.path.dirname(os.path.abspath(a.salida)), exist_ok=True)
    with open(a.salida + '.pgm', 'wb') as f:
        f.write(f'P5\n# generado desde {os.path.basename(a.sdf)}\n{ancho} {alto}\n255\n'.encode())
        f.write(bytes(v for fila in img for v in fila))
    with open(a.salida + '.yaml', 'w') as f:
        f.write(f'image: {os.path.basename(a.salida)}.pgm\nmode: trinary\nresolution: {a.resolucion}\n'
                f'origin: [{x0:.3f}, {y0:.3f}, 0.0]\nnegate: 0\noccupied_thresh: 0.65\nfree_thresh: 0.25\n')
    print(f'{a.salida}.pgm: {ancho} x {alto} celdas, {len(rects)} cajas, origen ({x0:.2f}, {y0:.2f})')


if __name__ == '__main__':
    main()
