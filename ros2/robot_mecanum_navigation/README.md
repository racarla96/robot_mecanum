# robot_mecanum_navigation

Navegación autónoma con [EasyNav](https://easynavigation.github.io) (Intelligent Robotics Lab, URJC), aprovechando
que el robot es holonómico: el controlador MPPI de EasyNav en modo `omni` manda `linear.x`, `linear.y` y
`angular.z`, así que el robot se desplaza en lateral y en diagonal y orienta el chasis por separado.

| Pieza de EasyNav | Plugin | Qué hace aquí |
| --- | --- | --- |
| maps_manager | `easynav_costmap_maps_manager/CostmapMapsManager` | Mapa estático `maps/<map>.yaml` + obstáculos del lidar + inflado |
| localizer | `easynav_costmap_localizer/AMCLLocalizer` | AMCL sobre ese mapa; publica `map → odom` (odometría del TF `odom → base_footprint`) |
| planner | `easynav_costmap_planner/CostmapPlanner` | A* sobre el mapa de costes, replanificando cada segundo |
| controller | `easynav_mppi_controller/MPPIController` | MPPI con `motion_model: omni`, `heading_mode: goal` |

La configuración está en [`config/easynav_mppi_omni.yaml`](config/easynav_mppi_omni.yaml). EasyNav publica un
`TwistStamped` que el launch lleva directamente a `/mecanum_drive_controller/reference`.

## Instalación

El MPPI y el MPC holonómicos solo están en la rama `rolling` de EasyNav (la 0.5 de apt/`jazzy` los tiene solo
para diferencial), y esa rama compila en Jazzy. Se instala desde fuentes con los commits probados:

```bash
cd ~/ws/src
vcs import < robot_mecanum/ros2/robot_mecanum_navigation/easynav.repos
cd ~/ws && rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release \
  --packages-up-to robot_mecanum_navigation easynav_costmap_maps_manager easynav_costmap_localizer \
  easynav_costmap_planner easynav_mppi_controller
```

## Uso

Simulación (Gazebo, mundo `sala`, sin ventana de Gazebo; la navegación abre RViz):

```bash
ros2 launch robot_mecanum_bringup gazebo.launch.py world:=sala headless:=true
ros2 launch robot_mecanum_navigation navigation.launch.py use_sim_time:=true
```

En RViz, "2D Goal Pose" manda un objetivo (`/goal_pose`) y "2D Pose Estimate" recoloca el AMCL. También desde
consola: `ros2 topic pub --once /goal_pose geometry_msgs/msg/PoseStamped "{header: {frame_id: map}, pose: {position: {x: 2.5, y: -0.5}}}"`.

Prueba automática (6 objetivos por la sala, con tabla de resultados y la trayectoria en CSV):

```bash
ros2 run robot_mecanum_navigation prueba_navegacion --ros-args -p use_sim_time:=true -p csv:=/tmp/tray.csv
```

Robot real: `robot.launch.py` (modo `ros2_control`, el que publica odometría), el driver del RPLIDAR
(`slam.launch.py` arranca uno, o `rplidar_ros` a mano) y `navigation.launch.py map:=<tu_mapa>`.

| Argumento | Por defecto | |
| --- | --- | --- |
| `slam` | `no` | `slam_toolbox` o `slamkit`: mapear y navegar a la vez (ver abajo) |
| `map` | `sala` | `maps/<map>.yaml` de este paquete |
| `params_file` | `config/easynav_mppi_omni.yaml` | Parámetros de EasyNav |
| `use_sim_time` | `false` | `true` con Gazebo |
| `rviz` | `true` | RViz con mapa, costmap, partículas, camino y trayectoria del MPPI |

## Mapear y navegar a la vez

Con `slam:=slam_toolbox` o `slam:=slamkit`, EasyNav no usa un mapa guardado ni AMCL: el mapa y la pose son los del
SLAM. `robot_mecanum_easynav/TfLocalizer` lee su TF `map → odom`, y `mapa_slam` pasa su mapa al mapa de costes
haciendo transitables, con un coste, las celdas aún desconocidas para que el robot pueda explorar.

En simulación, todo en un solo launch (MVSim en la sala, slam_toolbox, EasyNav y RViz):

```bash
ros2 launch robot_mecanum_navigation mapeo_mvsim.launch.py
```

"2D Goal Pose" en RViz manda el objetivo; puede estar en zona sin ver, mientras caiga dentro del rectángulo del mapa.
SLAMKit no se puede simular (lee el lidar por el puerto serie), así que en simulación lo sustituye slam_toolbox.

En el robot real, con `robot.launch.py` en marcha:

```bash
ros2 launch robot_mecanum_bringup slam.launch.py slam:=slamkit
ros2 launch robot_mecanum_navigation navigation.launch.py slam:=slamkit
```

Resultado en MVSim (dic. 2026, sin mapa previo, los seis objetivos de `prueba_navegacion`): seis de seis alcanzados en
dos pasadas, con error < 0,10 m (la tolerancia del sistema) según la pose del SLAM. En ~22 m de recorrido esa pose se
separó como mucho 2 cm de la real del simulador.

![El mapa crece mientras el robot navega](../../docs/img/easynav_mapeo_mvsim.png)

## Mapas

- `maps/sala.yaml`: generado del mundo de Gazebo con `ros2 run robot_mecanum_navigation sdf_a_mapa <mundo.sdf> maps/sala`
  (rasteriza las cajas estáticas a la altura del lidar).
- `maps/departamento_disa.yaml`: departamento DISA, hecho con el robot real y SLAMKit (23 dic. 2026).
- Para el robot real: hacer el mapa con `slam.launch.py`, guardarlo con
  `ros2 run nav2_map_server map_saver_cli -f ros2/robot_mecanum_navigation/maps/casa` y lanzar con `map:=casa`
  (con `--symlink-install` no hace falta recompilar). Con SLAMKit hay que añadir
  `-t /slamware_map --ros-args -p map_subscribe_transient_local:=false -p save_map_timeout:=10.0`. EasyNav carga los mapas por ruta relativa al paquete.

## Orientación mientras se mueve

`heading_mode` en `config/easynav_mppi_omni.yaml`:

| Valor | Comportamiento |
| --- | --- |
| `goal` (elegido) | Toma desde el principio la orientación del objetivo y llega desplazándose en lateral/diagonal |
| `path` | Mira hacia donde va (como un diferencial) y corrige en lateral |
| `free` | La orientación que menos cueste |
| `hold` | Mantiene la orientación con la que recibió el objetivo |

## Resultado en simulación (Gazebo, dic. 2026)

Seis objetivos por la sala con `prueba_navegacion`: los seis alcanzados, error final < 0,10 m (la tolerancia
del sistema) y < 0,05 rad, usando velocidad lateral de hasta 0,30 m/s. Tras ~25 m recorridos, la pose del AMCL
difería unos 5 cm de la real de Gazebo.

![Trayectoria en la sala](../../docs/img/easynav_sala_mppi_omni.png)

## Pendiente

- Probar en el robot real: la velocidad configurada (0,3 m/s y 1 rad/s; hasta ahora se ha probado a 0,1 y 0,2 m/s), altura real del lidar (`min_height` de los
  filtros) y la pose del lidar en el URDF.
- Localizarse con AMCL en `departamento_disa` (`map:=departamento_disa`) con el robot real; necesita `/scan`.
- Aviso en RViz cuando el objetivo cae fuera del mapa: EasyNav solo lo dice en la consola (`outside the map`).

## Navegar en simulación con el mapa del departamento

```bash
ros2 launch robot_mecanum_navigation navegacion_mvsim.launch.py
```

El mapa hecho con el robot real hace de mapa de EasyNav y también de mundo de MVSim (`mvsim/departamento_disa.world.xml`).
Cinco objetivos con `prueba_navegacion` en el pasillo (dic. 2026), a 0,3 m/s: cinco de cinco, error < 0,10 m.

## Resultado en el robot real (23 dic. 2026)

Con `slam:=slamkit`, SLAMKit en la Raspberry Pi y EasyNav en el PC: objetivos a 4-6 cm del punto marcado, según la pose de
SLAMKit, a 0,1 m/s por cable y a 0,2 m/s por wifi (tramo de 7 m).
