# Cinemática mecanum

Parámetros: R = 0,05 m (radio de rueda), Lx = Ly = 0,15 m (semidistancias entre ejes), L = Lx + Ly.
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
