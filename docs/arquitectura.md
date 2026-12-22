# Arquitectura

## Capas

"PC" es el ordenador con ROS 2: la Raspberry Pi 4 de a bordo o un portátil.

| Capa | Dónde | Frecuencia | Qué hace |
| --- | --- | --- | --- |
| Navegación, teleoperación, trayectorias | PC (ROS 2 Jazzy) | 10–20 Hz | Publica la velocidad deseada del robot |
| `mecanum_drive_controller` (modo ros2_control) | PC | 40 Hz | Cinemática inversa y odometría a partir de los encoders |
| Puente ros2serial | PC: `rosserial_server` | — | Lleva los topics al Due por el puerto serie |
| Cinemática inversa (modo autónomo) | Due | Al recibir `cmd_vel` | Twist → 4 velocidades de rueda |
| Control de velocidad de rueda | Due | 40 Hz (T = 25 ms) | Controlador discreto identificado; salida en voltios |
| Escalado a PWM | Due | 40 Hz | PWM = u / V_alim · 4095, con V_alim = 10,5 V fijos (salida del regulador) |
| Supervisión de batería | Due | 10 Hz | Detección de celdas (3S o 4S), aviso, corte por descarga |
| Watchdog | Due | 40 Hz | Para los motores si no llegan consignas en 500 ms |

El Due siempre cierra los lazos de velocidad de rueda. La cinemática puede estar en el Due (modo autónomo,
el que prefieres para usarlo sin ros2_control) o en el PC con `mecanum_drive_controller` (modo ros2_control,
el estándar para Nav2 y simulación). El firmware acepta los dos: obedece a la última consigna recibida.

## Comunicación: ros2serial

Se usa [ros2serial](https://github.com/ramonvp/ros2serial) de Ramón Viedma, un port de rosserial a ROS 2 con
serialización CDR. En el PC corre `rosserial_server` (`serial_node`) y en el Due la librería generada con
`ros2 run rosserial_stm32 make_libraries`. Los topics del Due aparecen en el PC como topics ROS 2 normales.

| Topic | Tipo | Sentido | Frecuencia | Uso |
| --- | --- | --- | --- | --- |
| `wheel_cmd` | `std_msgs/Float32MultiArray` [ω1..ω4, rad/s] | PC → Due | 40 Hz | Modo ros2_control |
| `cmd_vel` | `geometry_msgs/Twist` | PC → Due | ≥ 5 Hz | Modo autónomo (cinemática en el Due) |
| `wheel_state` | `std_msgs/Float32MultiArray` [pos1..4 rad, vel1..4 rad/s] | Due → PC | 40 Hz | Estado de las juntas |
| `odom_twist` | `geometry_msgs/Twist` | Due → PC | 20 Hz | Velocidad del robot por cinemática directa |
| `battery_state` | `sensor_msgs/BatteryState` | Due → PC | 1 Hz | Tensión, corriente, celdas, estado |

Orden de ruedas en todos los arrays: delantera izquierda, delantera derecha, trasera izquierda, trasera derecha.

## Paquetes ROS 2 (`ros2/`)

| Paquete | Contenido |
| --- | --- |
| `robot_mecanum_description` | URDF/xacro del robot, bloque `ros2_control` (hardware real, mock o Gazebo) y fricción mecanum para Gazebo |
| `robot_mecanum_hardware` | Plugin `hardware_interface::SystemInterface` que habla con el Due a través de los topics de ros2serial |
| `robot_mecanum_bringup` | Configuración de controladores y launch files: robot real, robot sin ros2_control, mock y Gazebo |

## Firmware (`firmware/`)

| Carpeta | Estado |
| --- | --- |
| `due_ros2serial/` | Firmware actual: ros2serial, doble modo, batería, watchdog |
| `due_microros/` | Versión micro-ROS de junio de 2025, sustituida por la anterior |
| `legacy_simulink_rosserial/` | Versión Simulink + rosserial ROS 1 Noetic |

## Simulación

- **Gazebo (gz sim Harmonic)**: robot completo con `gz_ros2_control`; mismos controladores que el robot real.
  Las ruedas mecanum se simulan con fricción anisótropa (μ1 = 1 en la dirección del rodillo, μ2 = 0).
- **MVSim**: robot completo con el Due simulado (`robot_mecanum_sim`). Necesita el fork
  [racarla96/mvsim](https://github.com/racarla96/mvsim), que añade las ruedas mecanum. Ver
  [ros2/README.md](../ros2/README.md).
