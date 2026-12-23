# Paquetes ROS 2 (Jazzy)

| Paquete | Qué hace |
| --- | --- |
| `robot_mecanum_description` | URDF/xacro, bloque `ros2_control` (`hardware:=real|mock|gazebo`) y fricción mecanum para Gazebo |
| `robot_mecanum_hardware` | `SystemInterface` de ros2_control que habla con el Due a través de los topics de ros2serial |
| `robot_mecanum_sim` | Arduino Due simulado para MVSim: el lazo del firmware y los motores como controlador ros2_control de par |
| `robot_mecanum_bringup` | `controllers.yaml` (`mecanum_drive_controller` + `joint_state_broadcaster`), launch files y mundos de Gazebo y MVSim |
| `robot_mecanum_navigation` | Navegación autónoma con EasyNav (MPPI holonómico, AMCL, A*): [README](robot_mecanum_navigation/README.md) |
| `robot_mecanum_easynav` | Localizador de EasyNav que usa la pose de slam_toolbox o SLAMKit, para mapear y navegar a la vez |

## Instalación

```bash
mkdir -p ~/ws/src && cd ~/ws/src
git clone <este repo> robot_mecanum
git clone -b jazzy https://github.com/ramonvp/ros2serial
git clone -b ros2 https://github.com/Slamtec/rplidar_ros   # driver del RPLIDAR C1 (el de apt aún no lo soporta)
cd ~/ws && rosdep install --from-paths src --ignore-src -y
colcon build --symlink-install && source install/setup.bash
```

## Uso

| Comando | Para qué |
| --- | --- |
| `ros2 launch robot_mecanum_bringup robot.launch.py` | Robot real, cinemática en el PC con ros2_control |
| `ros2 launch robot_mecanum_bringup robot.launch.py mode:=autonomo` | Robot real, cinemática en el Due |
| `ros2 launch robot_mecanum_bringup robot.launch.py fake_due:=true` | Igual, con un simulador del Due en vez del robot |
| `ros2 launch robot_mecanum_bringup mock.launch.py` | Controladores con hardware simulado de ros2_control |
| `ros2 launch robot_mecanum_bringup gazebo.launch.py` | Simulación física en Gazebo Harmonic |
| `ros2 launch robot_mecanum_bringup gazebo.launch.py world:=sala` | Gazebo en una sala con paredes (para SLAM y navegación) |
| `ros2 launch robot_mecanum_bringup gazebo.launch.py headless:=true` | Gazebo sin ventana (el lidar funciona igual) |
| `ros2 launch robot_mecanum_navigation navigation.launch.py` | Navegación con EasyNav (junto a `robot.launch.py` o `gazebo.launch.py ... use_sim_time:=true`) |
| `ros2 launch robot_mecanum_bringup mvsim.launch.py` | Simulación física en MVSim (`world:=sala` para SLAM) |
| `ros2 launch robot_mecanum_navigation mapeo_mvsim.launch.py` | Todo en uno: MVSim en la sala, slam_toolbox mapeando y EasyNav navegando, con RViz |
| `ros2 launch robot_mecanum_navigation navegacion_mvsim.launch.py` | Todo en uno: MVSim en el departamento DISA (`world:=sala` para la sala) y EasyNav con el mapa ya hecho, con RViz |
| `ros2 launch robot_mecanum_bringup slam.launch.py` | SLAM con el RPLIDAR C1 y slam_toolbox (junto a `robot.launch.py`) |
| `ros2 launch robot_mecanum_bringup slam.launch.py slam:=slamkit` | SLAM con SLAMKit de SLAMTEC ([tamiya_slamkit](https://github.com/racarla96/tamiya_slamkit)) |
| `ros2 launch robot_mecanum_description view.launch.py` | Ver el modelo en RViz |

En todos los casos el robot se mueve publicando `geometry_msgs/Twist` en `/cmd_vel`; la odometría está en
`/mecanum_drive_controller/odometry` y el TF `odom → base_footprint` (el controlador lo publica en
`~/tf_odometry`; los launch lo remapean a `/tf`). En `mode:=autonomo` no hay odometría ni TF, así que el SLAM
necesita el modo `ros2_control`.

## RPLIDAR C1 y SLAM

El URDF incluye el lidar (`urdf/rplidar_c1.xacro`, frame `laser`). Su pose se pasa a todos los launch con
`laser_x`, `laser_y`, `laser_z` y `laser_yaw` (por defecto centrado, 13,98 cm sobre el eje de las ruedas: provisional, la
torre apoyada en el chasis). En Gazebo es un `gpu_lidar` que publica `/scan` como el real.

Debajo del lidar va la torre impresa con la IMU SLAMTEC (`urdf/torre_lidar_imu.xacro`, pieza en
[hardware/cad/torre_lidar_imu](../hardware/cad/torre_lidar_imu)). La torre y la IMU (frame `imu_link`) siguen la pose
del lidar, así que solo hay que medir una: con la torre montada, `laser_z` = altura desde el eje de las ruedas a la
superficie donde apoya la IMU + 0,0698 m. En MVSim y Gazebo la IMU simulada publica `/imu/data_raw` a 100 Hz (giro y
aceleración, sin orientación); en el robot real todavía no hay driver. `torre:=false` quita la torre y la IMU.

**Odometría con la IMU:** `mvsim.launch.py` fusiona por defecto las ruedas (`vx`, `vy`, giro) y el giro de la IMU con el EKF
de `robot_localization` (`config/ekf_imu.yaml`). El EKF publica `/odometry/filtered` y el TF `odom → base_footprint`, que
usan slam_toolbox y EasyNav. `imu:=false` vuelve a la odometría de las ruedas. En `robot.launch.py` está apagado por
defecto hasta que haya un driver que publique `/imu/data_raw`; en Gazebo todavía no está conectado. SLAMKit sigue
recibiendo `/mecanum_drive_controller/odometry`.

`slam.launch.py` tiene dos modos:

- `slam:=slam_toolbox`: driver `rplidar_ros` (C1 a 460800 baudios, `lidar_port:=/dev/ttyUSB0` o `/dev/rplidar`) y
  `slam_toolbox` online async (`config/slam_toolbox.yaml`). Con Gazebo: `lidar:=false use_sim_time:=true`.
- `slam:=slamkit`: necesita el workspace de tamiya_slamkit como underlay y su contenedor `slamkit_core` en marcha
  (el lidar lo lee `slamwared`). Entrega la odometría del controlador a SLAMKit, lanza el SDK con frames
  `slamkit_*`, `slamkit_map_to_odom` publica `map → odom` desde `/robot_pose` y `slamkit_scan` pasa su scan a `/scan`
  (frame `laser`). La pose del lidar en
  `config/slamware_customized.json` de tamiya_slamkit tiene que coincidir con `laser_x/y/yaw`.

Plan de la primera prueba en el robot real, por fases: [docs/prueba_robot_real.md](../docs/prueba_robot_real.md).

Los parámetros `lx` y `ly` (semidistancias entre ruedas) deben coincidir en el launch, en
`config/controllers.yaml` (`sum_of_robot_center_projection_on_X_Y_axis = lx + ly`) y en el `config.h` del firmware.

## Qué está comprobado (dic. 2026, ROS 2 Jazzy de RoboStack)

- Los tres paquetes compilan; el test de carga del plugin pasa.
- `robot.launch.py fake_due:=true`: los dos controladores se activan y un `/cmd_vel` lateral de 0,2 m/s da
  odometría lateral correcta.
- Fricción mecanum en Gazebo (`test/check_gazebo_mecanum.py`, gz sim 8 sin ROS): avance, lateral, giro y
  diagonal con error < 1 % respecto a la cinemática ideal.
- `robot.launch.py fake_due:=true` + `slam.launch.py lidar:=false` con un `/scan` sintético: slam_toolbox
  construye el mapa y el árbol `map → odom → base_footprint → base_link → laser` está completo.
- `slamkit_map_to_odom` con `/robot_pose` sintética: `map → base_footprint` coincide con la pose de SLAMKit.
- `gazebo.launch.py world:=sala headless:=true` completo (gz sim 8.16, `gz_ros2_control` y `gpu_lidar` con render
  EGL por software): controladores activos y `/scan` a 10 Hz. Encima, EasyNav con MPPI holonómico alcanza 6/6
  objetivos ([robot_mecanum_navigation](robot_mecanum_navigation/README.md)).
- **Robot real (23 dic. 2026):** `robot.launch.py` con el Due y SLAMKit en la Raspberry Pi 4, y EasyNav en el PC, por
  Ethernet y por wifi. Odometría a 40 Hz, scan a 10 Hz y mapa a 5 Hz. En 8,3 m, la odometría y SLAMKit difieren
  1 cm en distancia.
- **Pendiente de probar:** `slam:=slam_toolbox` con el RPLIDAR real.
- `rosserial_server` no compila con Boost ≥ 1.87 (usa `io_service` y `deadline_timer`); con la Boost 1.83 de
  Ubuntu 24.04 compila normalmente.

## Simulación con MVSim

`mvsim.launch.py` es `robot.launch.py` con MVSim en el lugar del Due, los motores y el lidar: ejecuta el lazo del
firmware y tiene los mismos topics, controladores y modos que el robot real. Necesita MVSim con la clase de vehículo `mecanum`, que de momento está en un fork: ver
[robot_mecanum_bringup/mvsim/README.md](robot_mecanum_bringup/mvsim/README.md).
