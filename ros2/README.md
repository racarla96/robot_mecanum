# Paquetes ROS 2 (Jazzy)

| Paquete | Qué hace |
| --- | --- |
| `robot_mecanum_description` | URDF/xacro, bloque `ros2_control` (`hardware:=real|mock|gazebo`) y fricción mecanum para Gazebo |
| `robot_mecanum_hardware` | `SystemInterface` de ros2_control que habla con el Due a través de los topics de ros2serial |
| `robot_mecanum_bringup` | `controllers.yaml` (`mecanum_drive_controller` + `joint_state_broadcaster`) y launch files |

## Instalación

```bash
mkdir -p ~/ws/src && cd ~/ws/src
git clone <este repo> robot_mecanum
git clone -b jazzy https://github.com/ramonvp/ros2serial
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
| `ros2 launch robot_mecanum_description view.launch.py` | Ver el modelo en RViz |

En todos los casos el robot se mueve publicando `geometry_msgs/Twist` en `/cmd_vel`; la odometría está en
`/mecanum_drive_controller/odometry` y el TF `odom → base_footprint`.

Los parámetros `lx` y `ly` (semidistancias entre ruedas) deben coincidir en el launch, en
`config/controllers.yaml` (`sum_of_robot_center_projection_on_X_Y_axis = lx + ly`) y en el `config.h` del firmware.

## Qué está comprobado (dic. 2026, ROS 2 Jazzy de RoboStack)

- Los tres paquetes compilan; el test de carga del plugin pasa.
- `robot.launch.py fake_due:=true`: los dos controladores se activan y un `/cmd_vel` lateral de 0,2 m/s da
  odometría lateral correcta.
- Fricción mecanum en Gazebo (`test/check_gazebo_mecanum.py`, gz sim 8 sin ROS): avance, lateral, giro y
  diagonal con error < 1 % respecto a la cinemática ideal.
- **Pendiente de probar:** `gazebo.launch.py` completo con `gz_ros2_control`, y `rosserial_server` con el Due
  real. `rosserial_server` no compila con Boost ≥ 1.87 (usa `io_service` y `deadline_timer`); con la Boost 1.83 de
  Ubuntu 24.04 compila normalmente.

## Simulación con MVSim

MVSim (dic. 2026) solo tiene dinámicas diferencial y Ackermann. Para simular el robot mecanum en MVSim habría que
añadirle una clase de vehículo mecanum; mientras tanto, la simulación física es la de Gazebo.
