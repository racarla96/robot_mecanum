# Firmware del Arduino Due con ros2serial

Firmware actual del robot. Cierra los 4 lazos de velocidad de rueda a 40 Hz y habla con el PC por
[ros2serial](https://github.com/ramonvp/ros2serial) (rosserial para ROS 2). Acepta dos modos de mando y
obedece a la última consigna recibida:

| Topic (entrada) | Tipo | Modo |
| --- | --- | --- |
| `wheel_cmd` | `std_msgs/Float32MultiArray` [FL, FR, RL, RR] rad/s | ros2_control (`mecanum_drive_controller` en el PC) |
| `cmd_vel` | `geometry_msgs/Twist` | Autónomo: la cinemática inversa se hace en el Due |

Publica `wheel_state` (posición y velocidad de las 4 ruedas, 40 Hz), `odom_twist` (cinemática directa, 20 Hz) y
`battery_state` (`sensor_msgs/BatteryState`, 1 Hz).

Reposo: si la referencia de las 4 ruedas es cero durante `IDLE_RELEASE_MS` (1 s) suelta los motores para que no
suenen, aunque sigan llegando ceros. Se reactivan en el siguiente ciclo (25 ms) al llegar una referencia distinta de
cero. Sueltos no frenan: en una rampa solo retiene el rozamiento de la reductora.

Seguridad: si no llegan consignas en 500 ms suelta los motores; con la batería por debajo de 3,3 V por celda
durante 2 s corta los motores hasta reiniciar (y apaga el convertidor si `POWER_ENABLE_PIN` está cableado).

## Compilar y subir

```bash
pip install platformio
cd firmware/due_ros2serial
pio run -t upload        # puerto de programación del Due, /dev/ttyACM0
pio test -e native       # tests de cinemática, controlador y batería en el PC
```

Toda la configuración (geometría, signos de motores y encoders, pines, alimentación) está en
[include/config.h](include/config.h).

## En el PC

```bash
ros2 launch robot_mecanum_bringup robot.launch.py                 # modo ros2_control
ros2 launch robot_mecanum_bringup robot.launch.py mode:=autonomo  # cinemática en el Due
ros2 run teleop_twist_keyboard teleop_twist_keyboard              # publica /cmd_vel (holonómico: teclas en mayúscula)
```

## Librería ros2serial

`lib/ros2serial_lib` es un subconjunto (std_msgs, geometry_msgs, sensor_msgs) de la librería que genera
ros2serial. Para regenerarla con más mensajes:

```bash
ros2 run rosserial_stm32 make_libraries /tmp/out
cp -r /tmp/out/ros2serial_lib/<paquete> lib/ros2serial_lib/
```

En el Due el constructor por defecto de `ArduinoHardware` elige `Serial1`, porque el core define `USBCON`.
El firmware fuerza `Serial` (puerto de programación) con `nh.getHardware()->setPort(&Serial)`.

## Qué está comprobado

- Los tests de `test/` pasan (11/11) en el PC.
- El firmware compila y enlaza para el Due con arm-none-eabi-gcc 14.2 y ArduinoCore-sam: 37 KB de flash
  (de 512 KB) y 6 KB de RAM (de 96 KB).
- Probado en el robot el 2026-12-21, con las ruedas en el aire y una fuente de 12 V antes del INA226 y del regulador
  de 10,5 V:
  - Los 4 motores y encoders funcionan, y los signos `MOTOR_SIGN` / `ENCODER_SIGN` y la posición de cada rueda son
    correctos.
  - Con `rosserial_server` (fork `racarla96/ros2serial`, 115200 baudios), `wheel_state` llega a 40 Hz y
    `battery_state` marca 12,34 V. `wheel_cmd` y `cmd_vel` mueven las ruedas, `odom_twist` sigue a la consigna y el
    watchdog suelta los motores a los 500 ms.
- `lib/ros2serial_lib/ros/cdr.h` cuenta la alineación CDR desde el final de la encapsulación, como Fast-CDR. Sin
  ese arreglo los mensajes con `double` (`Twist`) llevan 4 bytes de relleno de más: `rosserial_server` no los
  puede publicar y los `cmd_vel` que recibe el Due se leen mal.
