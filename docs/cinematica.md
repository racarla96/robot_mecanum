# Cinemática mecanum

Parámetros: R = 0,05 m (radio de rueda), Lx y Ly semidistancias entre ejes, L = Lx + Ly.
Se usa Lx = Ly = 0,15 m (L = 0,30 m), confirmado por Rafa (dic. 2026); los parámetros de simulación del
artículo traen Ly = 0,1025 m (L = 0,2525 m). Si se corrige tras medir en el robot, hay que poner el mismo valor en
`firmware/due_ros2serial/include/config.h`, `ros2/robot_mecanum_bringup/config/controllers.yaml` y el URDF.
Orden de ruedas: 1 delantera izquierda, 2 delantera derecha, 3 trasera izquierda, 4 trasera derecha.

Inversa (velocidad del robot → velocidad angular de rueda):

```text
w1 = (vx - vy - L·wz) / R
w2 = (vx + vy + L·wz) / R
w3 = (vx + vy - L·wz) / R
w4 = (vx - vy + L·wz) / R
```

Directa (encoders → velocidad del robot):

```text
vx = ( w1 + w2 + w3 + w4) · R/4
vy = (-w1 + w2 + w3 - w4) · R/4
wz = (-w1 + w2 - w3 + w4) · R/(4L)
```

Es la misma convención que usa `mecanum_drive_controller` de ros2_controllers.
