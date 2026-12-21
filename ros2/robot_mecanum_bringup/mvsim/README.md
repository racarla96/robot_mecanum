# Simulación en MVSim

Ficheros del robot para [MVSim](https://github.com/MRPT/mvsim):

| Fichero | Qué es |
| --- | --- |
| `robot_mecanum.vehicle.xml` | Vehículo `mecanum`: ruedas con rodillos a ±45°, motores Pololu 37D 70:1, RPLIDAR C1 |
| `empty.world.xml` | Suelo plano (como `worlds/empty.sdf`) |
| `sala.world.xml` | Sala de 8 x 6 m con tabique y obstáculos (como `worlds/sala.sdf`) |

```bash
ros2 launch robot_mecanum_bringup mvsim.launch.py               # mundo vacío
ros2 launch robot_mecanum_bringup mvsim.launch.py world:=sala   # sala, para SLAM
```

Mismas interfaces que el robot real y Gazebo: `/cmd_vel`, `/mecanum_drive_controller/odometry`, TF
`odom → base_footprint`, `/joint_states` y `/scan` (frame `laser`). MVSim publica `/clock` y la pose real en
`/base_pose_ground_truth`.

## MVSim con ruedas mecanum

MVSim 2.3.2 (dic. 2026) no tiene ruedas mecanum. La clase de vehículo `mecanum` y el contacto de rodillos están en
la rama `mecanum-wheels` del fork [racarla96/mvsim](https://github.com/racarla96/mvsim/tree/mecanum-wheels),
pendiente de proponerse a MRPT/mvsim. Hasta que llegue a los paquetes de ROS, se compila en el workspace:

```bash
cd ~/ws/src
git clone -b mecanum-wheels --recursive https://github.com/racarla96/mvsim
cd ~/ws && rosdep install --from-paths src --ignore-src -y   # MRPT >= 3.6 desde los paquetes de ROS
colcon build --symlink-install --packages-up-to robot_mecanum_bringup mvsim
```

Si `rosdep` no encuentra MRPT 3 para tu distro, el PPA `ppa:joseluisblancoc/mrpt3-stable` lo tiene (es el que usa
el CI de MVSim).

## Modelo

- **Ruedas:** cada una solo transmite fuerza a lo largo del eje del rodillo que toca el suelo; en la dirección
  perpendicular rueda libre. MVSim resuelve esa fuerza con Coulomb (`mu = 0,8`), la dinámica de la rueda y la
  reacción del chasis, así que el robot patina si se pide más de lo que da la tracción.
- **Motores** (parámetros reidentificados de `modelado/`): inercia reflejada 0,008 kg·m², fuerza
  contraelectromotriz como amortiguamiento `Kt·Ke/R = 0,15 N·m·s/rad`, par máximo de bloqueo a 12 V
  (`Kt·12/R = 2,66 N·m`) y el rozamiento de Coulomb de la reductora (~0,09 N·m) como resistencia a la rodadura.
  Juntos dan la recta par-velocidad del motor (velocidad en vacío 17,6 rad/s).
- **Lazo de velocidad de cada rueda:** PI con la misma constante de tiempo que el firmware (~0,5 s). Se puede
  cambiar con las variables `wheel_kp` y `wheel_ki` del `<include>` del vehículo.
- **Masa:** 3,11 kg de chasis + lidar y 4 x 0,35 kg de ruedas (4,5 kg, por pesar).
- **Lidar:** 360°, 500 rayos, 10 Hz, 12 m, ruido 1 cm, en `laser_x/y/z/yaw` (los mismos argumentos que el URDF).

Los launch pasan `lx`, `ly` y la pose del lidar al mundo con variables de entorno `ROBOT_MECANUM_*`; sin ellas
valen 0,15 m y el lidar centrado 12 cm sobre el eje de las ruedas. El contorno del chasis está fijo para
`lx = ly = 0,15`.

Comprobado sin ROS, con la librería de MVSim de la rama (las órdenes de rueda como las da
`mecanum_drive_controller`): avance, lateral, giro y diagonal alcanzan la velocidad pedida con error < 0,5 %,
la odometría coincide con la pose real y la constante de tiempo es 0,55 s. **Pendiente:** el launch completo
con ROS 2 Jazzy.
