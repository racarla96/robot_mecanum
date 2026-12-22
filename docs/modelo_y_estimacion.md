# Modelo cinemático, dinámico y filtro de Kalman

Este documento reúne el modelo del robot que usan el firmware, ros2_control y la simulación, y propone cómo
estimar su estado con los sensores que tiene hoy. Los símbolos sin valor numérico (masa, inercias) hay que
medirlos o identificarlos; no los he inventado.

## 1. Notación

| Símbolo | Significado | Valor |
| --- | --- | --- |
| R | Radio de rueda | 0,05 m |
| Lx, Ly | Semidistancia entre ejes (longitudinal y lateral) | ver nota |
| L | Lx + Ly | — |
| N | Reducción | 70 |
| CPR | Cuentas por vuelta del motor (cuadratura) | 64 → 4480 por vuelta de rueda |
| m, Iz | Masa e inercia de guiñada del robot | por medir |
| Iw | Inercia de cada rueda + reductora vista desde la rueda | por identificar |
| ω_i | Velocidad angular de la rueda i (1 = del. izq., 2 = del. der., 3 = tras. izq., 4 = tras. der.) | rad/s |
| v = [vx, vy, ωz] | Velocidad del robot en su propio marco (x adelante, y izquierda) | — |
| q = [X, Y, θ] | Pose en el marco del mundo | — |

**Nota sobre L:** el firmware usa Lx = Ly = 0,15 m (L = 0,30 m), pero los parámetros de simulación del artículo
(`modelado/dual_rate_ekf/Simulation/s_sim_robot_params.m`) usan Lx = 0,150 m y Ly = 0,1025 m (L = 0,2525 m).
Hay que medirlo en el robot; un error en L se traduce directamente en error de giro de la odometría.

## 2. Cinemática

Con rodillos a 45° y sin deslizamiento, las velocidades de rueda dependen linealmente de la velocidad del robot:

```math
\boldsymbol{\omega} = \frac{1}{R} J \, \mathbf{v}, \qquad
J = \begin{bmatrix} 1 & -1 & -L \\ 1 & 1 & L \\ 1 & 1 & -L \\ 1 & -1 & L \end{bmatrix}
```

La cinemática directa usa la pseudoinversa, porque hay 4 ruedas y 3 grados de libertad:

```math
\mathbf{v} = R \, J^{+} \boldsymbol{\omega} = \frac{R}{4}
\begin{bmatrix} 1 & 1 & 1 & 1 \\ -1 & 1 & 1 & -1 \\ -\tfrac{1}{L} & \tfrac{1}{L} & -\tfrac{1}{L} & \tfrac{1}{L} \end{bmatrix}
\boldsymbol{\omega}
```

La redundancia es útil: el residuo r = ω − (1/R) J v̂ solo es distinto de cero si alguna rueda desliza o
patina. Su componente útil es r_s = ω1 + ω2 − ω3 − ω4 (delanteras menos traseras), que debería valer 0; sirve como detector de deslizamiento.

Paso al marco del mundo:

```math
\dot X = v_x\cos\theta - v_y\sin\theta, \qquad
\dot Y = v_x\sin\theta + v_y\cos\theta, \qquad
\dot\theta = \omega_z
```

## 3. Dinámica aproximada

### 3.1 Motor con reductora (por rueda)

Es el modelo identificado en `modelado/motor`, con estado [ω_i, i_i] y la tensión u_i como entrada:

```math
L_a \frac{di_i}{dt} = u_i - R_a i_i - K_e N \omega_i, \qquad
\tau_i = \eta N K_t \, i_i - b\,\omega_i
```

Como la constante eléctrica (L_a/R_a ≈ ms) es mucho más rápida que la mecánica, se puede despreciar L_a:

```math
\tau_i \approx k_u u_i - k_\omega \omega_i, \qquad k_u = \frac{\eta N K_t}{R_a}, \quad k_\omega = \frac{\eta N^2 K_t K_e}{R_a} + b
```

### 3.2 Cuerpo rígido con ruedas mecanum (sin deslizamiento)

Por conservación de potencia, los pares de rueda generan sobre el cuerpo la fuerza generalizada
Q = (1/R) Jᵀ τ. La energía cinética incluye las ruedas, con Jᵀ J = diag(4, 4, 4L²). En el marco del robot:

```math
\begin{aligned}
m_e(\dot v_x - v_y\omega_z) &= \tfrac{1}{R}(\tau_1+\tau_2+\tau_3+\tau_4) - c_x v_x \\
m_e(\dot v_y + v_x\omega_z) &= \tfrac{1}{R}(-\tau_1+\tau_2+\tau_3-\tau_4) - c_y v_y \\
I_e\,\dot\omega_z &= \tfrac{L}{R}(-\tau_1+\tau_2-\tau_3+\tau_4) - c_\omega \omega_z
\end{aligned}
\qquad m_e = m + \frac{4 I_w}{R^2}, \quad I_e = I_z + \frac{4 I_w L^2}{R^2}
```

c_x, c_y y c_ω agrupan la fricción de rodadura y la de los rodillos. En mecanum, c_y suele ser bastante mayor
que c_x, porque en lateral trabajan los rodillos.

### 3.3 Modelo lineal de control

Si se sustituye τ_i de 3.1 y ω = (1/R) J v, y se desprecian los términos de Coriolis (v·ωz pequeños a las
velocidades de este robot), queda un sistema lineal de 3 estados con 4 entradas:

```math
M\dot{\mathbf v} = -\Big(C + \frac{k_\omega}{R^2}J^\top J\Big)\mathbf v + \frac{k_u}{R} J^\top \mathbf u,
\qquad M = \mathrm{diag}(m_e, m_e, I_e), \; C = \mathrm{diag}(c_x, c_y, c_\omega)
```

Al ser Jᵀ J diagonal, los tres ejes quedan desacoplados. Cada uno es un primer orden con su propia constante de
tiempo, que se puede identificar con escalones en vx, vy y ωz igual que se hizo con los motores.

Con los parámetros del motor reidentificados (`docs/identificacion_motor.md`) y la masa del URDF, este modelo
da constantes de tiempo de unos 72 ms en vx y vy y 58 ms en ωz. La inercia de rotor y reductora reflejada al
cuerpo (4 I_w / R²) equivale a unos 13 kg, frente a los 4,4 kg del robot: domina la dinámica.

Límite de velocidades alcanzables (octaedro), con un 90 % de la velocidad máxima de rueda:
|vx| + |vy| + (Lx + Ly)·|ωz| ≤ 0,75 m/s.

### 3.4 Límites del modelo

- Supone que no hay deslizamiento. En mecanum real hay bastante, sobre todo en giro y en suelo liso.
- Los rodillos dan un contacto discontinuo, con vibración a la frecuencia de paso de rodillo.
- El TB6612 satura a 1,2 A continuos y 3 A de pico, lo que limita el par mucho antes que el motor.
- La simulación en Gazebo (`ros2/robot_mecanum_description`) reproduce la cinemática mecanum con fricción
  anisótropa, y el modelo Simscape (`modelado/robot_simscape`) incluye los rodillos.

## 4. Filtro de Kalman con los sensores actuales

### 4.1 Qué se mide hoy

| Sensor | Mide | Frecuencia | Ruido aproximado |
| --- | --- | --- | --- |
| Encoders (x4) | ω_i | 40 Hz | Cuantización 2π/(4480·0,025) = 0,056 rad/s → σ ≈ 0,016 rad/s |
| INA226 (shunt 10 mΩ) | Tensión y corriente total de batería | 1–10 Hz | Resolución de 0,25 mA y 1,25 mV |
| Mando | u_i (tensión aplicada) | 40 Hz | Conocido |

No hay sensor de orientación ni de posición absoluta. Con solo encoders, θ deriva en cuanto las ruedas
deslizan. Recomiendo añadir una IMU (giróscopo en z, por ejemplo BNO055 o ICM-20948) para observar ωz de
forma independiente. Para corregir posición, una medida absoluta lenta: balizas de ultrasonido como en el
artículo, una cámara cenital o un LiDAR con AMCL.

### 4.2 Filtro A: velocidad del robot (lineal, se puede ejecutar en el Due)

- Estado: x = [vx, vy, ωz]
- Predicción: el modelo lineal de 3.3, discretizado con T = 25 ms (x_{k+1} = A_d x_k + B_d u_k).
- Medida: z = [ω1 … ω4], H = (1/R) J, R_k = σ² I₄ con σ ≈ 0,02 rad/s.
- Opcional, con IMU: añadir la fila [0 0 1] para el giróscopo y el sesgo del giróscopo como cuarto estado.

Al ser lineal e invariante, la ganancia de Kalman converge a un valor fijo: se puede calcular offline en
MATLAB (`dlqe`/`kalman`) y en el Due queda solo una multiplicación de matrices de 3×4. La innovación
z − H x̂ sirve como detector de deslizamiento.

### 4.3 Filtro B: pose completa (EKF, en el PC)

- Estado: x = [X, Y, θ, vx, vy, ωz] (+ sesgo del giróscopo si hay IMU).
- Predicción con T = 25 ms:

```math
\begin{aligned}
X_{k+1} &= X_k + T(v_x\cos\theta - v_y\sin\theta) \\
Y_{k+1} &= Y_k + T(v_x\sin\theta + v_y\cos\theta) \\
\theta_{k+1} &= \theta_k + T\omega_z \\
\mathbf v_{k+1} &= A_d \mathbf v_k + B_d \mathbf u_k
\end{aligned}
```

- Jacobiano de la parte no lineal:

```math
F = \begin{bmatrix}
1 & 0 & -T(v_x\sin\theta + v_y\cos\theta) & T\cos\theta & -T\sin\theta & 0 \\
0 & 1 & \phantom{-}T(v_x\cos\theta - v_y\sin\theta) & T\sin\theta & \phantom{-}T\cos\theta & 0 \\
0 & 0 & 1 & 0 & 0 & T \\
0 & 0 & 0 & & A_d & \\
\end{bmatrix}
```

- Medidas: encoders con H = [0₄ₓ₃ | (1/R)J] a 40 Hz; giróscopo con H = [0 0 0 0 0 1]; absoluta (X, Y) o
  (X, Y, θ) cuando llegue. Si la medida absoluta llega con retardo o a ritmo irregular, se aplica el esquema
  dual-rate no uniforme del artículo: predecir a 40 Hz y corregir con la medida en el instante al que pertenece.

### 4.4 Recomendación práctica

1. Primero usar la odometría de `mecanum_drive_controller` (cinemática directa a partir de los encoders).
2. Cuando haya IMU, fusionar con `robot_localization` (`ekf_node`, modo 2D): odometría como velocidad
   (vx, vy, ωz) e IMU como ωz. Es el filtro B sin escribir código.
3. Implementar el filtro A en el Due solo si hace falta una mejor estimación de velocidad para el control o
   para detectar deslizamiento.
4. Identificar m_e, I_e, c_x, c_y y c_ω con escalones de velocidad grabados con `ros2 bag`. El vatímetro
   permite además estimar la potencia mecánica perdida en rozamiento.
