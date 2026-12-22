# Primera prueba del robot real con ROS 2 y el RPLIDAR C1

Plan por fases, de menos a más riesgo. No pases a la siguiente fase hasta que la anterior cumpla todos sus
criterios. Todo se ha comprobado en simulación (Due simulado, `fake_due`).

**Hecho en el robot (21 dic. 2026, ruedas en el aire):** motores, encoders y signos correctos, `wheel_cmd`, `cmd_vel` y
watchdog, desde el PC con fuente de 12 V. Desde la Raspberry Pi con una batería 4S, `cmd_vel` y el watchdog. **Falta:** desenchufar el USB con
una rueda girando (2b), ros2_control (2d), el corte por batería (2e), probar con una 3S y las fases 3 y 4.

Convenciones: `x` adelante, `y` a la izquierda, `z` arriba; ruedas en orden FL, FR, RL, RR.

## 0. Antes de empezar

**Geometría:** `lx = ly = 0,15 m` ya son los valores por defecto del firmware,
del URDF, de los launch y de `config/controllers.yaml`; no hace falta pasarlos.

**Pose del lidar** (en metros, con cinta o calibre):

| Qué | Dónde se usa |
| --- | --- |
| Pose del centro óptico del lidar respecto al centro del robot a la altura del eje de las ruedas (`laser_x`, `laser_y`, `laser_z`, `laser_yaw`) | launch; con SLAMKit también `lidar.installation_pose` de `tamiya_slamkit/config/slamware_customized.json` |

El lidar debe ir lo más alto posible y sin que nada del chasis corte el plano del láser (si algo lo corta,
ajusta `lidar.aperture` en SLAMKit o `min_laser_range` en `config/slam_toolbox.yaml`). El cable del C1 sale por
detrás: con el cable hacia atrás, `laser_yaw = 0`. Con la torre impresa montada, `laser_z` es la altura desde el eje de las
ruedas a la superficie donde apoya la IMU + 0,0698 m; sin ella, lanza con `torre:=false`.

**Seguridad:**

- Batería 3S o 4S cargada. El robot va sin fusible, así que nada corta un cortocircuito: revisa la polaridad y ten a
  mano cómo desconectarla en un segundo (conector accesible). Ver [alimentacion.md](alimentacion.md#sin-fusible).
- El firmware suelta los motores si no recibe consignas en 500 ms, y corta por debajo de 3,3 V/celda.
  Las dos cosas se comprueban en la fase 2 antes de poner el robot en el suelo.
- `MAX_WHEEL_SPEED = 16 rad/s` (0,8 m/s). Para las primeras pruebas en el suelo usa velocidades de 0,1-0,2 m/s.

**Software** en el ordenador que irá en el robot (Raspberry Pi 4 o portátil, Ubuntu 24.04 + ROS 2 Jazzy):

```bash
mkdir -p ~/ws/src && cd ~/ws/src
git clone https://github.com/racarla96/robot_mecanum.git     # git >= 2.29 (repo SHA-256)
git clone -b jazzy https://github.com/ramonvp/ros2serial
git clone -b ros2 https://github.com/Slamtec/rplidar_ros       # el de apt (2.1.4) aún no soporta el C1
cd ~/ws && rosdep install --from-paths src --ignore-src -y
colcon build --symlink-install && source install/setup.bash
sudo usermod -aG dialout $USER     # acceso a /dev/ttyACM0 y /dev/ttyUSB0 (volver a iniciar sesión)
```

Para SLAMKit, además, el workspace de [tamiya_slamkit](https://github.com/racarla96/tamiya_slamkit) (rama
`Jazzy`) compilado según su README (pasos 1-5), y su regla udev (`scripts/install_udev_rules.sh`, crea
`/dev/rplidar`). Se usa como *underlay*: `source ~/tamiya_slamkit/ros2_ws/install/setup.bash` y después
`source ~/ws/install/setup.bash`.

El Due (puerto de programación, `/dev/ttyACM0`) y el C1 (CP210x, `/dev/ttyUSB0` o `/dev/rplidar`) no chocan.

### Primera prueba con el portátil al lado del robot

Para no cargar con el portátil, ROS 2 corre en él y se camina junto al robot, con cable USB al Due y al lidar:

- Un solo cable del portátil a un **hub USB con alimentación propia** montado en el robot (o un hub alimentado
  desde la batería con un buck de 5 V), y del hub al Due y al C1 con cables cortos. Así solo hay un cable que
  tensar. USB 2.0 admite hasta 5 m por tramo; con más, usa un alargador activo.
- Asegura el cable al chasis con una brida, con algo de holgura, para que un tirón no arranque los conectores.
- El Due debe estar alimentado también por Vin (10,5 V del regulador, nunca una 4S directa), no solo por el USB: si se desconecta el cable, el Due
  sigue vivo y el watchdog de 500 ms suelta los motores. Esto se comprueba en la fase 2 (2b).
- Velocidad máxima 0,2 m/s, que es un paseo lento, y siempre detrás o al lado del robot, nunca delante.
- Con slam_toolbox no hay problema de cómputo; SLAMKit en el portátil ya funciona en x86_64 (README de
  tamiya_slamkit).

## Fase 1. Banco, sin batería (solo USB)

Objetivo: firmware cargado, comunicación y encoders.

```bash
cd ~/ws/src/robot_mecanum/firmware/due_ros2serial
pio test -e native            # 9/9 tests
pio run -t upload
ros2 launch robot_mecanum_bringup robot.launch.py mode:=autonomo
```

| Comprobación | Cómo | Criterio |
| --- | --- | --- |
| Hay comunicación | `ros2 topic hz /wheel_state` | ~40 Hz |
| Sin batería se detecta | `ros2 topic echo /battery_state` | tensión < 5 V, sin corte |
| Signo de encoders | Gira **a mano** cada rueda hacia delante y mira `ros2 topic echo /wheel_state` | La rueda que giras es la que cambia (FL, FR, RL, RR en ese orden) y su posición **aumenta** |

Si un encoder cuenta al revés, cambia su signo en `ENCODER_SIGN` de `config.h`; si cambia la rueda equivocada,
revisa `ENCODER_PINS`. Vuelve a subir y repite.

## Fase 2. Ruedas en el aire, con batería

Robot sobre una caja, las cuatro ruedas sin tocar nada. Conecta la batería.

```bash
ros2 launch robot_mecanum_bringup robot.launch.py mode:=autonomo
```

**2a. Rueda a rueda** (`wheel_cmd` en rad/s; 3 rad/s ≈ 0,15 m/s de rueda):

```bash
ros2 topic pub -r 10 /wheel_cmd std_msgs/msg/Float32MultiArray "{data: [3.0, 0.0, 0.0, 0.0]}"   # FL
```

Repite con FR, RL y RR. Criterio: gira **solo** esa rueda, **hacia delante**, y en `/wheel_state` su velocidad
se estabiliza en ~3 rad/s sin oscilar. Si gira hacia atrás: `MOTOR_SIGN`. Si gira otra rueda: `MOTOR_CHANNEL`.
Si gira bien pero la velocidad medida es negativa o se embala: el signo de encoder no casa con el de motor
(vuelve a la fase 1).

**2b. Watchdog:** con una rueda girando, corta el `ros2 topic pub` (Ctrl+C). Criterio: se para en menos de 0,5 s.
Repite **desenchufando el cable USB** del Due con la rueda girando (simula un tirón del cable): debe pararse
igual. Si sigue girando, no pases a la fase 4 con el portátil al lado: el Motor Shield mantiene el último PWM
si el Due deja de mandarle órdenes sin reiniciarse.

**2c. Movimientos del cuerpo** (`cmd_vel`, cinemática en el Due):

```bash
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.1}}"     # adelante
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist "{linear: {y: 0.1}}"     # izquierda
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist "{angular: {z: 0.5}}"    # giro a la izquierda
```

| Orden | FL | FR | RL | RR |
| --- | --- | --- | --- | --- |
| Adelante (`vx > 0`) | + | + | + | + |
| Izquierda (`vy > 0`) | − | + | + | − |
| Giro izquierda (`wz > 0`) | − | + | − | + |

**2d. Lo mismo con ros2_control** (cinemática en el PC):

```bash
ros2 launch robot_mecanum_bringup robot.launch.py
```

Repite 2c. Además: `ros2 topic hz /mecanum_drive_controller/odometry` ≈ 40 Hz y, con `rviz2`, el robot se mueve
en el frame `odom` en el sentido de la orden. Al dejar de mandar, se para (timeout de 0,5 s del controlador y del Due).

**2e. Corte por batería** (opcional, con fuente de laboratorio en vez de batería): baja la tensión por debajo de
3,3 V × celdas (9,9 V con 3S, 13,2 V con 4S) durante más de 2 s. Criterio: los motores se sueltan y no vuelven hasta reiniciar el Due.

## Fase 3. Lidar en el robot, robot quieto

Monta el lidar, conéctalo y lanza, en dos terminales:

```bash
ros2 launch robot_mecanum_bringup robot.launch.py laser_x:=<x> laser_z:=<z>
ros2 launch robot_mecanum_bringup slam.launch.py lidar_port:=/dev/ttyUSB0 rviz:=true      # slam_toolbox
```

Criterios: `/scan` a ~10 Hz; en RViz las paredes del scan quedan delante del robot cuando están delante
(si salen giradas 180°, `laser_yaw:=3.14159`); el scan no ve el propio chasis (si lo ve, sube `min_laser_range`).

## Fase 4. En el suelo, despacio

Espacio despejado de 3 × 3 m como mínimo, alguien con la mano en la desconexión de la batería.

1. Teleoperación a 0,1 m/s (`teleop_twist_keyboard`; baja la velocidad con `z` antes de mover, empieza en 0,5 m/s): adelante 1 m, lateral 1 m, giro de 90°. Compara con cinta métrica lo que marca
   `/mecanum_drive_controller/odometry`. Si el giro sale corto o largo de forma sistemática, el `lx + ly` real es
   distinto de 0,30 m: corrígelo en los tres sitios (firmware, `controllers.yaml` y argumentos `lx`/`ly`).
2. Mapa con slam_toolbox: recorre la habitación a 0,1-0,2 m/s, con giros suaves (sin IMU, la odometría derrapa
   en los giros rápidos). Guarda el mapa con el panel de slam_toolbox en RViz o
   `ros2 run nav2_map_server map_saver_cli -f mapa`.
3. Mapa con SLAMKit: con el contenedor `slamkit_core` en marcha (`docker compose up -d` en tamiya_slamkit,
   con `lidar.installation_pose` igual a `laser_x/y/yaw`):

   ```bash
   ros2 launch robot_mecanum_bringup slam.launch.py slam:=slamkit rviz:=true
   ```

   Criterios: `docker logs slamkit_core` muestra `ctrlbus disponible` y `Connected to A4M1`; `/robot_pose` a
   ~20 Hz; el mapa `/slamware_map` crece en RViz y el robot se ve en su sitio sobre él.

## Árbol de TF

```
map ──▶ odom ──▶ base_footprint ──▶ base_link ──▶ laser
 │   (slam)  (mecanum_drive_controller)  (URDF)       (URDF)
 └─▶ slamkit_odom, slamkit_robot_pose, slamkit_laser   (solo SLAMKit: TF propios del SDK, aislados)
```

Con SLAMKit, `map → odom` lo calcula `slamkit_map_to_odom` a partir de `/robot_pose`; el SDK publica sus propios
TF con nombres `slamkit_*` para no chocar con los del robot.
