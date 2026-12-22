# Raspberry Pi 4 del robot

Ordenador de a bordo. Ejecuta ROS 2 Jazzy y habla con el Arduino Due por USB (ros2serial, `/dev/ttyACM0`).
Se alimenta con un convertidor de 5 V propio, conectado antes del regulador de los motores: ver
[alimentacion.md](alimentacion.md).

## Imagen

| Dato | Valor |
| --- | --- |
| Sistema | Ubuntu Server 24.04.5 LTS, arm64, imagen preinstalada para Raspberry Pi |
| Archivo | `ubuntu-24.04.5-preinstalled-server-arm64+raspi.img.xz` |
| Origen | <https://cdimage.ubuntu.com/releases/24.04/release/> |
| SHA256 | `b23371a5c8d02f612c26e7c18cacb81c5a48f968c7c66a2645391320aa94351e` |
| Tarjeta | microSD de 32 GB (SE32G). La primera vez que arranca, la partición `writable` crece hasta ocupar toda la tarjeta |
| Grabada | 2026-12-21 |

Grabación desde el PC (Linux):

```bash
xzcat ubuntu-24.04.5-preinstalled-server-arm64+raspi.img.xz | sudo dd of=/dev/mmcblk0 bs=4M conv=fsync status=progress
```

Comprobar antes con `lsblk` que `/dev/mmcblk0` es la tarjeta. Si `dd` responde `Read-only file system`, está
puesto el seguro (pestaña LOCK) de la tarjeta o del adaptador: `cat /sys/block/mmcblk0/ro` vale 1.

## Configuración del primer arranque (cloud-init)

Después de grabar, se editan dos archivos de la partición `system-boot`. Hay copia en
[`raspberry_pi/user-data`](raspberry_pi/user-data) (sin la clave pública SSH) y [`raspberry_pi/network-config`](raspberry_pi/network-config). Los originales de la imagen se
diferencian de estos en lo siguiente:

| Archivo | Imagen original | Robot |
| --- | --- | --- |
| `user-data` | Usuario `ubuntu` con contraseña `ubuntu`, que hay que cambiar al entrar | Ver abajo |
| `network-config` | Solo `eth0` por DHCP | `eth0` por DHCP y `wlan0` como wifi de respaldo |
| `meta-data`, `config.txt`, `cmdline.txt` | Sin cambios | Sin cambios |

`user-data`:

- **Hostname** `robot-mecanum`. Se anuncia por mDNS con `avahi-daemon`, así que se puede entrar con
  `ssh racarla96@robot-mecanum.local`.
- **Usuario** `racarla96`, en los grupos `adm`, `dialout` (para `/dev/ttyACM0`), `plugdev`, `sudo` y `video`.
  Sustituye al usuario `ubuntu` de la imagen.
- **Acceso solo por clave SSH:** la clave `~/.ssh/id_ed25519.pub` del PC de Rafa. No hay contraseña
  (`lock_passwd: true`, `ssh_pwauth: false`) y `sudo` no la pide. Para poner una contraseña local, por ejemplo
  para entrar por consola con teclado y pantalla: `sudo passwd racarla96`.
- **Zona horaria** `Europe/Madrid`, locale `es_ES.UTF-8` y teclado `es`.
- **Paquetes del primer arranque:** `avahi-daemon`, `git` y `htop`, después de un `apt update`.

`network-config`:

- **`eth0`:** DHCP. El PC le da IP e internet al compartir su conexión (ver abajo).
- **`wlan0`:** wifi de respaldo, que se conecta al punto de acceso del móvil.
  - SSID `robot-mecanum`, clave `LpiCFvHVVKGnnSbZ` (WPA2). Hay que configurar el punto de acceso del móvil con esos mismos
    datos. Es un robot educativo y único, así que la clave se guarda aquí a propósito.
  - Dominio regulatorio `ES`.
- Las dos interfaces son `optional`, así que el arranque no espera a que haya red.

Para cambiar la wifi más adelante, ya en la RPi, editar `/etc/netplan/50-cloud-init.yaml` y ejecutar
`sudo netplan apply`.

## Compartir internet desde el PC por Ethernet

En el PC (Ubuntu, NetworkManager):

```bash
nmcli connection add type ethernet ifname <interfaz> con-name rpi-compartida ipv4.method shared ipv6.method ignore
nmcli connection up rpi-compartida
```

`<interfaz>` es el puerto Ethernet del PC donde va el cable a la RPi (`ip link`). También se puede hacer desde
Configuración → Red → Cableada → IPv4 → "Compartida con otros equipos". El PC toma la IP 10.42.0.1 y le da a la
RPi una IP de 10.42.0.0/24 por DHCP. Para encontrarla, si `robot-mecanum.local` no resuelve:
`cat /var/lib/NetworkManager/dnsmasq-*.leases`.

## Por qué la wifi va como cliente y no como punto de acceso

La RPi 4 tiene una sola radio. Si hace de punto de acceso, no puede conectarse a otra red a la vez sin
configuraciones frágiles, y además pierde internet por wifi. Con el punto de acceso en el móvil, el portátil y la
RPi se conectan los dos a él y tienen internet. Si algún día hace falta que la RPi sea el punto de acceso (para
usar el robot en el campo sin móvil), se puede crear con NetworkManager (`nmcli dev wifi hotspot`), pero
entonces se pierde este respaldo.

## Siguientes pasos

1. Primer arranque: cloud-init tarda 2–3 minutos en crear el usuario y aplicar la red.
2. Instalar ROS 2 Jazzy (`ros-jazzy-ros-base`).
3. Compilar `racarla96/ros2serial` (`rosserial_server`) y los paquetes `ros2/` de este repositorio.
4. Conectar el Due por USB y lanzar `robot_mecanum_bringup`.
5. Instalar el RPLIDAR C1 y SLAMKit siguiendo el tutorial de la rama `Jazzy` de `racarla96/tamiya_slamkit`:
   - SLAMKit va en Docker (`slamwared`) y hace falta el puente ROS 2 propio (`slamware_ros2_bridge`), porque
     `ros1_bridge` no funciona con Jazzy.
   - En aarch64 se usan los paquetes de `docs/slamkit/`. El tutorial está pensado para la Pi 5 y en una Pi
     real todavía no se ha probado; en la Pi 4 (también aarch64) debería ser igual.
   - Para el lidar: regla udev o `RPLIDAR_DEVICE=/dev/serial/by-id/usb-Silicon_Labs_CP2102N...` en `.env`
     (460800 baudios).
   - La odometría la da este robot: `odom_twist` del Due o `mecanum_drive_controller` publicando
     `nav_msgs/Odometry` en `/odom` a más de 20 Hz.
