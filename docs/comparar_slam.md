# Comparar SLAMKit y slam_toolbox en el robot real

El mismo recorrido, varias veces con cada SLAM, parando en marcas del suelo medidas con cinta. `comparar_slam` graba
cada pasada y después calcula:

- **Error frente a la cinta**: distancia entre donde el SLAM sitúa cada marca y donde está.
- **Cierre**: cuánto cambia la pose del SLAM al volver a la marca de salida. No depende de la cinta.
- **Parecido entre pasadas**: diferencia entre marcas y entre las paredes de los mapas. Comparar SLAMKit con
  slam_toolbox solo dice algo si se mira al lado de cuánto cambia cada uno entre sus propias pasadas.
- Lo mismo **solo con la odometría**, para ver cuánto corrige cada SLAM.

## Antes de empezar

1. Completa las fases 0 a 4 de [prueba_robot_real.md](prueba_robot_real.md), con los dos SLAM funcionando por separado.
2. La pose del lidar tiene que ser la misma en los dos: `laser_x`, `laser_y` y `laser_yaw` en `robot.launch.py`, y
   `lidar.installation_pose` en tamiya_slamkit.

## Preparar el suelo

1. Pega 5 o 6 cruces de cinta (A, B, C...) repartidas por toda la zona, no en línea. A es la salida.
2. Elige un origen y dos ejes perpendiculares (por ejemplo, dos paredes) y mide `x` e `y` de cada cruz. Mide también
   alguna distancia en diagonal entre cruces para detectar errores: tiene que coincidir con la calculada.
3. Escríbelo en `puntos.csv`, en metros:

   ```
   A,0.50,0.50
   B,2.10,0.55
   C,2.05,1.90
   D,0.60,1.85
   ```

4. Pon en el robot un puntero que casi toque el suelo, por ejemplo una varilla en el centro del frontal. Mide su
   posición respecto al centro del robot: `x` adelante, `y` a la izquierda. Si está 18 cm por delante, `--puntero 0.18 0`.

## Cada pasada

Haz 3 con cada SLAM, **alternándolos** (toolbox, slamkit, toolbox...), para que la batería y los cambios de la sala
afecten igual a los dos. Entre pasadas, cierra y vuelve a lanzar todo para empezar con el mapa vacío; con SLAMKit reinicia
también su contenedor (`docker compose restart` en tamiya_slamkit).

1. Pon el robot parado con el puntero en A y lanza, en dos terminales, el robot y uno de los dos SLAM:

   ```bash
   ros2 launch robot_mecanum_bringup robot.launch.py
   ros2 launch robot_mecanum_bringup slam.launch.py                  # slam_toolbox
   ros2 launch robot_mecanum_bringup slam.launch.py slam:=slamkit    # o SLAMKit
   ```

2. Empieza a grabar en otro terminal, con un nombre de carpeta nuevo:

   ```bash
   ros2 run robot_mecanum_bringup comparar_slam grabar --slam slam_toolbox --puntos puntos.csv \
       --puntero 0.18 0 --salida toolbox_1
   ```

   Con SLAMKit, `--slam slamkit --salida slamkit_1`.
3. Escribe `A` y pulsa Enter antes de moverte.
4. Teleopera a 0,1-0,2 m/s, siempre en el mismo orden (A, B, C, D...). En cada cruz, para con el puntero encima, espera un
   segundo, escribe su nombre y pulsa Enter. Si dice `NO GUARDADA`, corrige lo que indica y repite. `borrar` quita la última.
5. **Acaba en A**, con la misma orientación que al salir, márcala otra vez y escribe `fin`.

## Resultado

```bash
ros2 run robot_mecanum_bringup comparar_slam comparar toolbox_1 slamkit_1 toolbox_2 slamkit_2 toolbox_3 slamkit_3
```

Imprime las tablas y guarda `comparacion.png` con los mapas superpuestos. Colocar el puntero y medir con cinta ya mete en
torno a 1 cm, así que diferencias de ese tamaño entre los dos SLAM no significan nada. Cada carpeta lleva además un rosbag
con el lidar, la odometría, los mapas y los TF.

## Comprobado

- En MVSim (`world:=sala`), dos pasadas de 7 marcas con slam_toolbox, la segunda guardada como si fuera SLAMKit y con el
  mapa reenviado a `/slamware_map`: error medio de 0,9 y 0,5 cm, y rechaza las marcas hechas en movimiento.
- **Pendiente:** SLAMKit de verdad y el robot real.
