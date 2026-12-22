# Simulación y control del robot mecanum en MATLAB

Curso práctico, de la rueda al control de trayectoria, con los **parámetros reales** del robot:
chasis Nexus 4WD, 4 motores Pololu 37D 70:1 (12 V, encoder de 64 CPR), ruedas mecanum de 100 mm,
Arduino Due con Adafruit Motor Shield V2 (TB6612) y bus regulado a 12 V.

Las ecuaciones de referencia (cinemática, dinámica aproximada, filtro de Kalman) están en
[`docs/modelo_y_estimacion.md`](../../docs/modelo_y_estimacion.md). Aquí se usa la misma convención:

- Orden de ruedas **FL, FR, RL, RR**. Velocidad del cuerpo `nu = [vx; vy; wz]` (x adelante, y izquierda).
- `w = (1/r) J nu`, con `J = [1 -1 -(lx+ly); 1 1 (lx+ly); 1 1 -(lx+ly); 1 -1 (lx+ly)]` (igual que `mecanum_drive_controller`).

## Cómo ejecutarlo

Abre MATLAB en esta carpeta y ejecuta los scripts en orden (`p00_parametros`, `p01_cinematica`, ...).
Cada uno añade `lib/` al path. Todos los números están en `params_robot.m`.

| Necesita | Scripts |
| --- | --- |
| MATLAB base | p00, p01, p02, p05, p07 |
| Control System Toolbox (`ss`, `lsim`, `tf`, `c2d`) | p03, p04 |
| Optimization Toolbox (`quadprog`) | p06, p08, p09 |

También funciona en **GNU Octave 8** con los paquetes `control` y `optim` (así se ha probado).
El análisis de alcanzabilidad no usa CORA ni MPT: los zonotopos están programados en `lib/zono_*.m`.

Hay una explicación más completa, con las ecuaciones y todas las figuras, en [GUIA.md](GUIA.md). También es un capítulo del libro del robot (`docs/libro/build.sh`).

## Contenido

| Script | Qué enseña | Resultado con el robot real |
| --- | --- | --- |
| `p00_parametros` | Modelo del motor, validación con los escalones y los chirp de los 4 motores y variabilidad entre ellos | Error de 0,26 a 0,36 rad/s en velocidad. Entre motores, Ke varía menos de un 2 % y la fricción de Coulomb hasta un 31 %. El TB6612 (1,2 A) limita el par a 0,5 N·m, frente a 2,6 N·m del motor |
| `p01_cinematica` | Cinemática directa e inversa, espacio nulo, trasladarse girando y odometría | La cuantización del encoder no se acumula. La deriva viene del deslizamiento |
| `p02_saturacion` | **De la saturación del motor a la del cuerpo**: octaedro de velocidades, recortar o escalar, tensión de batería, banda de corriente y zonotopos de aceleración | Hasta 0,75 m/s adelante, 0,53 m/s en diagonal y 2,5 rad/s de giro. Recortar cada rueda tuerce la dirección hasta 16°; escalar las cuatro la conserva |
| `p03_dinamica` | Modelo cinemático, dinámico sin deslizamiento y con deslizamiento de rodillos | Constantes de tiempo de 72 ms (vx, vy) y 58 ms (wz). La inercia del rotor reflejada (13 kg equivalentes) pesa más que el robot (4,4 kg). Al arrancar a 12 V de golpe, el robot patina |
| `p04_pi_rueda` | PI de rueda a 40 Hz con prealimentación (2 grados de libertad), windup y antiwindup, límite de corriente y el controlador actual del firmware | Con prealimentación y polos separados (−30 y −1 rad/s) la rueda responde en unos 35 ms sin sobreoscilar. El PI clásico se pasa un 35 % y el controlador del firmware tarda unos 0,5 s |
| `p05_lyapunov` | Seguimiento con Lyapunov: demostración, saturación y **reparto del octaedro** (rho), más escalado temporal | Con una referencia imposible (225 % del octaedro), el escalado temporal se queda a 2 mm del camino. Las otras opciones se separan entre 9 y 12 cm de media |
| `p06_mpc` | MPC lineal variante en el tiempo con las restricciones del octaedro y de aceleración (QP) | Corrige el arranque en 1 s, cuando el Lyapunov con presupuesto tarda 5 s. Con una referencia imposible acorta el ocho para no quedarse atrás |
| `p07_alcanzabilidad` | Conjunto alcanzable en T s, tubo de error con zonotopos, comprobación con el modelo completo y elección de rho | Con 0,5 rad/s de error por rueda, el error queda por debajo de 17 mm (en el modelo completo, unos 9 mm). La realimentación necesita entre el 10 y el 27 % del octaedro |
| `p08_ejemplo_completo` | Todo junto: motores distintos, deslizamiento, PI, PWM, encoders y odometría, comparando Lyapunov y MPC con realimentación ideal o por odometría | Si se realimenta con la odometría, la pose real deriva entre 4 y 21 cm sin que nadie lo detecte. Por eso hacen falta una IMU, una medida absoluta y un filtro de Kalman |
| `p09_lyapunov_cbf` | Lyapunov desde cero, CLF-QP, **funciones barrera (CBF)** como filtro de seguridad que esquiva obstáculos respetando el octaedro, bloqueos y prueba con el modelo completo. Explicado en [LYAPUNOV_CBF.md](LYAPUNOV_CBF.md) | El filtro nunca choca en el modelo cinemático. Con el modelo completo, alfa = 8 choca (−54 mm) aunque se añada margen. Con alfa = 2 y el margen del tubo de p07 queda a +36 mm. Regla: alfa ≤ a_max/v_max ≈ 4 1/s |

`herramientas/reidentificar_motor.m` repite el ajuste del motor con los CSV y solo usa `fminsearch`.

## Ideas clave sobre saturación

1. **Motor a rueda.** La tensión limita la velocidad (`|w| <= (Vbus - R tc/Kt)/Ke ≈ 16,7 rad/s` a 12 V).
   La corriente limita el par y la aceleración (`|u - Ke w| <= R Imax`, que es una banda de solo 2,8 V con 1,2 A).
2. **Rueda a cuerpo.** `|w_i| <= wmax` equivale a `|vx| + |vy| + (lx+ly)|wz| <= r wmax`, que es un **octaedro**.
   La diagonal es la dirección más lenta (71 %) y girar le quita rapidez a la traslación.
3. **Cómo saturar.** Si se recorta cada rueda por separado, cambian la dirección y la curvatura y las ruedas acaban luchando entre sí.
   Si se escala el vector entero, la dirección se conserva. Mejor todavía es repartir el octaedro entre la prealimentación (rho)
   y la realimentación (1 - rho): así no se satura nunca y la demostración de Lyapunov sigue valiendo.
4. **El tamaño del reparto lo da la alcanzabilidad.** El tubo de error que causan las perturbaciones dice cuánta realimentación hace falta (p07).

## Parámetros pendientes de medir

`lx`, `ly`, la masa y `Iz` (en `params_robot.m` están marcados como `A MEDIR`). Para la masa se usa la del URDF:
3 kg de chasis y 0,35 kg por rueda. También falta el rozamiento rueda-suelo: se usa `mu = 0,3` del modelo Simscape.

Los ensayos del motor que usan `p00_parametros.m` y `herramientas/reidentificar_motor.m` están en
[`modelado/motor/identificacion/analysis`](../motor/identificacion/analysis).
