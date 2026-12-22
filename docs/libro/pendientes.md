# Qué falta

Revisión de diciembre de 2026 de todo el repositorio. Va ordenada por prioridad: primero lo que impide usar el
robot con seguridad, después lo que afecta a la calidad del control y al final lo que mejora el proyecto.

## 1. Antes de mover el robot

| Pendiente | Por qué importa | Dónde |
| --- | --- | --- |
| **Medir masa, Iz y rozamiento** | Solo afectan a la simulación. Lx = Ly = 0,15 m ya está confirmado | URDF, `params_robot.m` |
| **Probar el robot en el suelo** | El 21 de diciembre se probaron motores, encoders, signos, mando y watchdog con las ruedas en el aire, también desde la Raspberry con una 4S. Faltan el suelo, ros2_control, el corte por batería y una batería 3S | `docs/prueba_robot_real.md` |
| **Driver de motores** | El TB6612 da 1,2 A continuos y 3 A de pico. La simulación (p03, p08) muestra picos de 2 a 3,7 A al arrancar y de unos 2,2 A siguiendo un ocho. Hace falta limitar la aceleración en el firmware o cambiar a un driver de 5 A o más por canal | `docs/hardware.md`, p02 y p03 de MATLAB |
| **Confirmar la alimentación** | El esquema ya está hecho, pero falta confirmar el modelo del regulador LTC y que sea buck-boost (necesario con 3S), el convertidor de 5 V, la entrada Vin del Due y la tensión de los encoders | `docs/alimentacion.md` |
| **Detección de celdas** | Una 4S a 13,05 V o menos se detecta como 3S al arrancar y no cortaría hasta 2,5 V por celda. Se arregla fijando el número de celdas en `config.h` o rechazando las tensiones dudosas | `battery_monitor.h` |

## 2. Control y firmware

| Pendiente | Detalle |
| --- | --- |
| **Controlador de rueda lento** | El controlador del firmware es un PI (Kp ≈ 0,066, Ki ≈ 1,4) sin prealimentación, con una constante de tiempo de unos 0,5 s (p04, sección 4). Con la prealimentación `u = Ke·w_ref + R·tc/Kt·sign(w_ref)` y un PI de polos separados baja a unos 35 ms. El antiwindup implícito (realimenta la tensión saturada) está bien |
| **Margen de tensión para el PI** | `MAX_WHEEL_SPEED = 16 rad/s` supera lo alcanzable con los 10,5 V del regulador: `(10,5 − R·tc/Kt)/Ke` ≈ 14,5 rad/s. Conviene bajarlo a un 90 %, unos 13 rad/s (0,65 m/s) |
| **MATLAB a 10,5 V** | La simulación usa un bus de 12 V (`P.Vbus` en `params_robot.m`). El robot tiene 10,5 V, así que las velocidades máximas reales son menores |
| **Límite de aceleración o de corriente** | No existe. Es una banda de tensión `|u − Ke·w| ≤ R·Imax` (p02 y p04) o una rampa en `w_ref`. Protege el TB6612 y reduce el deslizamiento |
| **Saturación coherente** | El firmware ya escala las cuatro ruedas a la vez (`MecanumKinematics::limit`), que es lo correcto (p02). Falta que los controladores del PC (Nav2, teleoperación) conozcan el octaedro de velocidades `|vx| + |vy| + (Lx+Ly)|wz| ≤ r·wmax`. En `mecanum_drive_controller` solo hay límites por eje |
| **Controladores de trayectoria en ROS 2** | Lyapunov, MPC y el filtro de seguridad CBF solo existen en MATLAB. Falta un nodo ROS 2 que los ejecute (el filtro CBF iría entre Nav2 y `mecanum_drive_controller`), y para el MPC hace falta un solucionador QP en C++, por ejemplo OSQP o acados |

## 3. Estimación

| Pendiente | Detalle |
| --- | --- |
| **IMU** | La SLAMTEC está elegida y simulada, pero sin montar y sin driver en el robot real. Sin ella, la orientación deriva en cuanto las ruedas deslizan: en p08 la pose real se desvía entre 4 y 21 cm en dos vueltas a un ocho, y nada lo detecta |
| **Filtro de Kalman** | En simulación, `robot_localization` ya fusiona ruedas e IMU (`config/ekf_imu.yaml`). Falta usarlo en el robot real. El filtro de `docs/modelo_y_estimacion.md` (sección 4) no está implementado |
| **Medida absoluta de posición** | Balizas, cámara cenital o LiDAR con AMCL. Sin ella la posición siempre acaba derivando |

## 4. Modelado y validación

| Pendiente | Detalle |
| --- | --- |
| **Identificar el robot en el suelo** | El motor se identificó con la rueda en el aire. Faltan escalones en vx, vy y wz con el robot en el suelo para ajustar el modelo lineal de la sección 3.3 de `docs/modelo_y_estimacion.md`, que predice 72 ms en vx y vy y 58 ms en wz, y para estimar el deslizamiento |
| **Asignación motor–rueda** | Los ensayos M1–M4 se han asignado a FL, FR, RL y RR por suposición. Importa porque M2 tiene un 31 % más de fricción de Coulomb que la media: conviene saber en qué rueda está (o marcar los motores) |
| **Validar la simulación con datos reales** | No hay ensayos en lazo cerrado del robot completo para comparar con p08. Lo ideal es grabar un rosbag siguiendo el ocho y reproducirlo en MATLAB |
| **Probar en MATLAB** | Los scripts se han probado en GNU Octave 8, no en MATLAB. p03 y p04 necesitan Control System Toolbox, y p06 y p08 necesitan `quadprog` |

## 5. Proyecto

| Pendiente | Detalle |
| --- | --- |
| **Licencia** | El repositorio no tiene `LICENSE` en la raíz. Solo la tiene `modelado/motor/teoria` |
| **Integración continua** | No hay GitHub Actions. Lo útil sería compilar el firmware (`pio run`), pasar sus tests (`pio test -e native`), compilar los paquetes ROS 2 y generar este libro |
| **Lista de materiales** | No hay una lista de materiales con referencias y precios, sobre todo para el regulador LTC, el convertidor de 5 V, el INA226 y el nuevo driver |
| **Fotos del robot actual** | La documentación solo tiene el render del modelo Simscape |
