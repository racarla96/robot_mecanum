# Hardware

![Esquema eléctrico del robot](img/esquema_electrico.svg)

Lo que está a trazos en el esquema está por confirmar en el robot. Los detalles de la alimentación están en
[alimentacion.md](alimentacion.md).

## Componentes

| Componente | Modelo | Datos clave |
| --- | --- | --- |
| Chasis | Nexus Robot 4WD mecanum | Ruedas mecanum de 100 mm; Lx = Ly = 0,15 m (confirmado; los parámetros de simulación del artículo traen Ly = 0,1025 m) |
| Motores (x4) | Pololu 37D 70:1, 12 V, encoder 64 CPR | 150 rpm a 12 V; en vacío 0,2 A y en bloqueo 5,5 A según la web de Pololu (producto 4754), 0,11 A y 5,2 A según la tabla del datasheet usada en la identificación; 4480 cuentas/vuelta de rueda |
| Microcontrolador | Arduino Due (SAM3X8E) | Lógica 3,3 V, **pines no tolerantes a 5 V**; Vin 7–12 V (límite 6–16 V), nunca directo a una 4S |
| Driver | Adafruit Motor Shield V2 (TB6612 + PCA9685) | Motores 4,5–13,5 V; 1,2 A continuos y 3 A en picos de 20 ms por canal; PWM 12 bits por I2C |
| Batería | LiPo 3S o 4S, sin fusible | 9,9–12,6 V (3S) o 13,2–16,8 V (4S) |
| Vatímetro | INA226, shunt R010 (10 mΩ) | 0–36 V, I2C 0x40; bus 1,25 mV/LSB, shunt 2,5 µV/LSB |
| Regulador de motores | LTC (modelo por confirmar) | Salida constante de 10,5 V para el Motor Shield (`MOTOR_SUPPLY_REGULATED 1`) |
| Ordenador de a bordo | Raspberry Pi 4 (4 GB), Ubuntu Server 24.04 | ROS 2 Jazzy; 5 V y 3 A con su propio convertidor, conectado antes del regulador de motores. Ver [raspberry_pi.md](raspberry_pi.md) |
| Lidar | RPLIDAR C1 | USB a la Raspberry, 460800 baudios |
| SLAM | Tarjeta SLAMKit de SLAMTEC | USB a la Raspberry |
| IMU | SLAMTEC, bajo el lidar en la [torre impresa](../hardware/cad/torre_lidar_imu/README.md) | Sin montar todavía; en el robot real aún no hay driver |

## Conexiones

- Motor Shield V2 en el bus I2C `Wire1` del Due (pines SDA1/SCL1), dirección 0x60.
- INA226 en el bus `Wire` (pin 20 = SDA, pin 21 = SCL), dirección 0x40. Si no aparece en el escaneo, revisar
  que SDA y SCL no estén cruzados.
- Motores y encoders:

  | Rueda | Canal del Motor Shield | Encoder A | Encoder B |
  | --- | --- | --- | --- |
  | FL, delantera izquierda | M1 | 5 | 4 |
  | FR, delantera derecha | M2 | 3 | 2 |
  | RL, trasera izquierda | M3 | 9 | 8 |
  | RR, trasera derecha | M4 | 7 | 6 |

- Las señales A/B de los encoders van directas al Due, sin adaptador de nivel. Sus salidas van de 0 a Vcc y el Due no
  tolera 5 V, así que los encoders no se deben alimentar a más de 3,3 V. El fabricante especifica Vcc de 3,5 a 20 V;
  a 3,3 V queda algo por debajo.
- Puerto de programación del Due (`Serial`) conectado por USB a la Raspberry Pi (`/dev/ttyACM0`) para ros2serial.

## Limitaciones conocidas

- El TB6612 se queda corto para estos motores (2,6 A a máxima potencia, 5,5 A en bloqueo). En arranques
  bruscos puede saltar su protección térmica. Un driver de ≥ 5 A continuos por canal y ≥ 24 V mejora el robot
  con cualquier batería.

Datasheet del motor: [datasheets/pololu-37d-metal-gearmotors.pdf](../hardware/datasheets/pololu-37d-metal-gearmotors.pdf).
