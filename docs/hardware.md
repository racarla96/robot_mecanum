# Hardware

| Componente | Modelo | Datos clave |
| --- | --- | --- |
| Chasis | Nexus Robot 4WD mecanum | Ruedas mecanum de 100 mm; Lx = Ly = 0,15 m (confirmado; los parámetros de simulación del artículo traen Ly = 0,1025 m) |
| Motores (x4) | Pololu 37D 70:1, 12 V, encoder 64 CPR | 150 rpm a 12 V; en vacío 0,2 A y en bloqueo 5,5 A según la web de Pololu (producto 4754), 0,11 A y 5,2 A según la tabla del datasheet usada en la identificación; 4480 cuentas/vuelta de rueda |
| Microcontrolador | Arduino Due (SAM3X8E) | Lógica 3,3 V, **pines no tolerantes a 5 V**; Vin 7–12 V (límite 6–16 V) |
| Driver | Adafruit Motor Shield V2 (TB6612 + PCA9685) | Motores 4,5–13,5 V; 1,2 A continuos y 3 A en picos de 20 ms por canal; PWM 12 bits por I2C |
| Vatímetro | DFRobot SEN0291 (INA219) | 0–26 V, ±8 A, shunt 10 mΩ, I2C (0x40–0x45) |

## Conexiones

- Motor Shield V2 y vatímetro en el bus I2C `Wire1` del Due (pines SDA1/SCL1).
- Encoders (A, B) en los pines del Due: M1 = 5/4, M2 = 3/2, M3 = 9/8, M4 = 7/6.
- Encoders: Vcc 3,5–20 V y salidas de 0 a Vcc. Si se alimentan a 5 V hay que bajar A/B a 3,3 V
  (divisor o conversor de nivel) antes de entrar al Due.
- Puerto de programación del Due (`Serial`) para la comunicación con el PC.

## Limitaciones conocidas

- El TB6612 se queda corto para estos motores (2,6 A a máxima potencia, 5,5 A en bloqueo). En arranques
  bruscos puede saltar su protección térmica. Un driver de ≥ 5 A continuos por canal y ≥ 24 V mejora el robot
  con cualquier batería.

Datasheet del motor: [datasheets/pololu-37d-metal-gearmotors.pdf](../hardware/datasheets/pololu-37d-metal-gearmotors.pdf).
