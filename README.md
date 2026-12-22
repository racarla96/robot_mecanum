# Robot Mecanum

Robot holonómico de 4 ruedas mecanum (chasis Nexus 4WD) con motores Pololu 37D 70:1, Arduino Due,
Adafruit Motor Shield V2, vatímetro INA226 y Raspberry Pi 4 con ROS 2 Jazzy. Funciona con baterías LiPo 3S o 4S. Este repositorio reúne en uno solo los 9 repositorios en los que
se desarrolló el robot, con su historial de git completo.

## Documentación

| Documento | Contenido |
| --- | --- |
| [docs/hardware.md](docs/hardware.md) | Componentes, esquema eléctrico, conexiones y pines |
| [docs/alimentacion.md](docs/alimentacion.md) | Baterías 3S y 4S, regulador de 10,5 V, montaje sin fusible y corte por descarga |
| [docs/raspberry_pi.md](docs/raspberry_pi.md) | Imagen, usuario, red y cloud-init de la Raspberry Pi 4 |
| [docs/arquitectura.md](docs/arquitectura.md) | Capas de control, firmware y paquetes ROS 2 |
| [docs/cinematica.md](docs/cinematica.md) | Cinemática directa e inversa mecanum (resumen) |
| [docs/modelo_y_estimacion.md](docs/modelo_y_estimacion.md) | Cinemática, dinámica aproximada y filtro de Kalman |
| [docs/identificacion_motor.md](docs/identificacion_motor.md) | Modelo e identificación del motor DC |
| [docs/historial.md](docs/historial.md) | De qué repositorio viene cada carpeta |

## Estructura

```text
docs/                         documentación unificada
firmware/
  due_ros2serial/             firmware actual: ros2serial, doble modo, batería, watchdog
  due_microros/               firmware micro-ROS (jun. 2025)          ← ros2_mecanum_robot
  legacy_simulink_rosserial/  firmware Simulink + rosserial ROS 1     ← Simulink_Arduino_..._Noetic
ros2/                         paquetes ROS 2 Jazzy: descripción, hardware ros2_control, bringup y Gazebo
hardware/
  cad/nexus_4wd/              descripción y mallas del chasis Nexus   ← Nexus_Robot_Mecanum_4WD
  cad/base/                   tapa delantera (SolidWorks)             ← Robot_Mecanum_Wheel_Base
  datasheets/
modelado/
  motor/teoria/               modelo del motor DC y referencias       ← Ident_Ident_Model_State_Space_Pololu_Motor_70
  motor/identificacion/       identificación en espacio de estados    ← Identification_DC_Motor_State_Space_with_Matlab
  motor/v1_simscape/          primera identificación (2021)           ← Ident_Model_Simscape_Pololu_Motor_70_OLD
  robot_simscape/             modelo Simscape Multibody del robot     ← Simscape_Robot_Mecanum
  dual_rate_ekf/              simulaciones del artículo dual-rate EKF ← MECANUM_WHEEL_MOBILE_3nd_iteration
```

## Puesta en marcha rápida

```bash
# Firmware (ver firmware/due_ros2serial/README.md)
cd firmware/due_ros2serial && pio run -t upload
# PC con ROS 2 Jazzy (ver ros2/README.md)
ros2 launch robot_mecanum_bringup robot.launch.py        # robot real
ros2 launch robot_mecanum_bringup gazebo.launch.py       # simulación
```

## Publicación

Si usas los modelos, cita: R. Pizá, R. Carbonell, V. Casanova, Á. Cuenca y J. J. Salt Llobregat,
*Nonuniform Dual-Rate Extended Kalman-Filter-Based Sensor Fusion for Path-Following Control of a Holonomic
Mobile Robot with Four Mecanum Wheels*, Applied Sciences, 2022. https://doi.org/10.3390/app12073560 ·
[vídeo](https://youtu.be/Ygz6oj7O_UY)
