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

MVSim ocupa el lugar del Arduino Due, los motores y el lidar; lo demás es lo mismo que lanza `robot.launch.py`:

```
/cmd_vel ─ mecanum_drive_controller ─ RobotMecanumSystem ─ wheel_cmd ──► Due simulado ─ par ─► MVSim
                                                         ◄─ wheel_state ─ (firmware + motores) ◄─ ruedas
```

- El **Due simulado** (`robot_mecanum_sim`) compila `config.h` y `robot_core` del firmware, así que un cambio de
  parámetros o de lazo en `firmware/due_ros2serial` llega a la simulación al recompilar. Tiene los mismos topics
  (`wheel_cmd`, `cmd_vel`, `wheel_state`, `odom_twist`, `battery_state`) y el mismo watchdog de 500 ms.
- `mode:=autonomo` funciona igual que en `robot.launch.py`: sin ros2_control, el Due obedece a `/cmd_vel`.
- Interfaces del robot: `/cmd_vel`, `/mecanum_drive_controller/odometry`, TF `odom → base_footprint`,
  `/joint_states`, `/scan` (frame `laser`) y `/imu/data_raw` (frame `imu_link`). MVSim publica además `/clock` y la pose real en
  `/base_pose_ground_truth`.
- Para probar el corte por batería: `ros2 param set /robot_mecanum/due battery_voltage 12.8`.

Comprobación automática en el mundo vacío (avance, lateral, giro y diagonal: pedido, odometría y pose real):

```bash
ros2 run robot_mecanum_bringup prueba_mvsim --ros-args -p use_sim_time:=true
```

Odometría con y sin IMU frente a la pose real, en un recorrido con giros bruscos:

```bash
ros2 run robot_mecanum_bringup prueba_imu --ros-args -p use_sim_time:=true
```

| Error final tras ~39 s | Ruedas | Ruedas + IMU |
| --- | --- | --- |
| Suelo normal (`mu` 0,8), 2 pasadas | 0,7-1,5°, 3-8 mm | 0,03-0,06°, 6-12 mm |
| Suelo resbaladizo (`mu` 0,15), 1 pasada | 4,7°, 47 mm | 0,03°, 30 mm |

La IMU simulada no tiene sesgo (bias), así que la real derivará más.

## MVSim con ruedas mecanum

Las ruedas mecanum están en la rama `develop` de [MRPT/mvsim](https://github.com/MRPT/mvsim) desde el 24 dic 2026
([PR 222](https://github.com/MRPT/mvsim/pull/222)). La 2.3.3 y las anteriores no las tienen, así que hasta que los
paquetes de ROS traigan una versión posterior, MVSim se compila en el workspace:

```bash
cd ~/ws/src
git clone -b develop --recursive https://github.com/MRPT/mvsim
cd ~/ws && rosdep install --from-paths src --ignore-src -y   # MRPT >= 3.6 desde los paquetes de ROS
colcon build --symlink-install --packages-up-to robot_mecanum_bringup mvsim
```

Si ya tenías el fork racarla96/mvsim en `src/mvsim`, bórralo o cámbialo por el oficial antes de compilar.

Si `rosdep` no encuentra MRPT 3 para tu distro, el PPA `ppa:joseluisblancoc/mrpt3-stable` lo tiene (es el que usa
el CI de MVSim).

## Modelo

- **Ruedas:** cada una solo transmite fuerza a lo largo del eje del rodillo que toca el suelo; en la dirección
  perpendicular rueda libre. MVSim resuelve esa fuerza con Coulomb (`mu = 0,8`), la dinámica de la rueda y la
  reacción del chasis, así que el robot patina si se pide más de lo que da la tracción.
- **Motores** (parámetros reidentificados de `modelado/`): `par = Kt·(V − Ke·ω)/R` con R = 2,3 Ω, Kt = 0,51 y un Ke
  por motor, alimentados a los 10,5 V del regulador (par de bloqueo 2,33 N·m, ~15,4 rad/s en vacío). PWM a cero es
  `RELEASE`: el motor queda suelto. Inercia reflejada 0,008 kg·m² y rozamiento de Coulomb de la reductora
  (~0,10 N·m, el mismo en las cuatro ruedas) como resistencia a la rodadura.
- **Lazo de velocidad de cada rueda:** el del firmware, a 40 Hz y con la resolución de los encoders.
- **Masa:** 3,25 kg de chasis, lidar, IMU y torre y 4 x 0,35 kg de ruedas (4,65 kg, por pesar).
- **Lidar:** 360°, 500 rayos, 10 Hz, 12 m, ruido 1 cm, en `laser_x/y/z/yaw` (los mismos argumentos que el URDF).
- **IMU:** 100 Hz, giro y aceleración con ruido supuesto, 57,5 mm bajo el plano del láser. El simulador es plano: no hay
  cabeceo ni balanceo.

Los launch pasan `lx`, `ly` y la pose del lidar al mundo con variables de entorno `ROBOT_MECANUM_*`; sin ellas
valen 0,15 m y el lidar centrado 13,98 cm sobre el eje de las ruedas. El contorno del chasis está fijo para
`lx = ly = 0,15`.

## Parecido con el robot real

Medido con el robot levantado el 21 dic 2026 y el modelo en las mismas condiciones
(`robot_mecanum_sim/test/test_due_model.cpp`):

| | Robot | Simulación |
| --- | --- | --- |
| 30 % de PWM en vacío | ~3000 cuentas/s (~40 rpm) | 2880 / 2680 / 2810 / 2820 (FL, FR, RL, RR) |
| Escalón de 3 rad/s | llega en ~2 s | 2,94 rad/s a los 2 s |
| `cmd_vel` de 0,1 m/s, `odom_twist` | 0,099 m/s | 0,100 m/s |

`mvsim.launch.py` completo con ROS 2 Jazzy (RoboStack, dic. 2026) y `prueba_mvsim`, en los dos modos: avance y lateral
a 0,2 m/s, giro a 0,5 rad/s y diagonal alcanzan lo pedido con error < 1 %, la odometría coincide con la pose real y el
robot para al dejar de mandar. `wheel_state` sale a 40 Hz, `odom_twist` a 20, `battery_state` a 1 y `/scan` a 10.

En régimen permanente la rueda sigue lo pedido casi sin error porque el lazo tiene integrador; donde se nota el robot
real es en los transitorios (unos 2 s hasta la velocidad pedida) y al parar.

**Sin comparar todavía:** el robot en el suelo. La fricción de los rodillos (`mu`), la masa (4,65 kg, por pesar) y qué
motor va en cada rueda son supuestos; con un registro de `cmd_vel`, `odom_twist` y la distancia real recorrida se
pueden ajustar. Tampoco se simula el retardo del puerto serie.
