# Simulación y control en MATLAB

Este capítulo recorre el robot de abajo arriba: del motor a la rueda, de la rueda al cuerpo y del cuerpo a la
trayectoria. En cada nivel se presta atención a la **saturación**. Cada sección corresponde a un script de
`modelado/matlab/` (`p00` … `p08`). Todos los números están en `params_robot.m`, y las figuras se han generado
con esos scripts en GNU Octave 8. Cómo ejecutarlos y qué toolboxes necesitan se explica en
[README.md](README.md).

Convención: ruedas FL, FR, RL, RR; velocidad del cuerpo $\nu = [v_x, v_y, \omega_z]^\top$ en ejes del robot
($x$ adelante, $y$ izquierda); $r = 0{,}05$ m; $L = l_x + l_y$.

## 1. Parámetros y modelo del motor (`p00`)

Referido al eje de salida (tras la reductora 70:1), el motor con su rueda es

$$
L_m \frac{di}{dt} = u - R\,i - K_e\,\omega, \qquad
J \frac{d\omega}{dt} = K_t\,i - \tau_c\,\mathrm{sign}(\omega) - b\,\omega - \tau_{carga}.
$$

| Parámetro | Valor | Origen |
| --- | --- | --- |
| $R$ | 2,3 Ω | Hoja de datos (12 V / 5,2 A) |
| $K_t$ | 0,51 N·m/A | Hoja de datos (2,65 N·m / 5,2 A) |
| $K_e$ | 0,69 V·s/rad | Ensayos de los 4 motores |
| $J$ | 0,0082 kg·m² | Ensayos (rotor reflejado + reductora + rueda) |
| $\tau_c$ | 0,11 N·m | Ensayos (fricción de Coulomb) |
| $b$ | ≈ 0 | Ensayos |
| $L_m$ | ≈ 5 mH | Mal identificable a 40 Hz |

Hay dos detalles en la identificación que conviene conocer:

1. **El INA219 mide la corriente de la batería.** Con PWM, $i_{bat} = d\cdot i_{motor}$, donde $d$ es el ciclo de trabajo. Si no
   se tiene en cuenta, a baja tensión la corriente parece mucho menor de lo que es y el ajuste sale incoherente.
2. **Con la rueda en el aire solo se identifica $K_t/J$.** Por eso $K_t$ se fija con la hoja de datos. Que
   $K_t < K_e$ en el eje de salida se explica por el rendimiento de la reductora ($\eta \approx 0{,}74$).

Cada motor tiene sus propios parámetros (`herramientas/reidentificar_motor.m` repite el ajuste). Con ellos el modelo
reproduce los escalones de los cuatro motores con un error de 0,26 a 0,30 rad/s en velocidad y de 0,015 a 0,02 A
en corriente.

![Validación del modelo con los ensayos en escalón de los 4 motores (rojo: medida; negro: modelo)](figuras/p00_parametros_2.png)

### Variabilidad entre los cuatro motores

Los cuatro motores son del mismo modelo, pero no se comportan igual. Con la misma entrada, a 12,35 V, M1 llega a 17,4 rad/s
y M4 a 16,8 rad/s, un 3,5 % menos. El ajuste físico separa bien de dónde viene la diferencia:

| Motor | $K_e$ [V·s/rad] | $J$ [kg·m²] | $\tau_c$ [N·m] |
| --- | --- | --- | --- |
| M1 | 0,678 | 0,00803 | 0,090 |
| M2 | 0,678 | 0,00819 | 0,133 |
| M3 | 0,687 | 0,00816 | 0,097 |
| M4 | 0,698 | 0,00798 | 0,086 |

$K_e$ y $J$ apenas cambian (menos del 2 %). **La fricción de Coulomb cambia hasta un 31 %**: M2 tiene bastante más
rozamiento que los demás.

Si en cada escalón se ajusta un modelo lineal de primer orden, $\omega_{k+1} = a\,\omega_k + b\,u_k$, salen tantos
modelos como escalones (los 28 de la identificación original). La ganancia local crece con la tensión, de
1,2 a 1,4 rad/s/V, y la constante de tiempo pasa de 55 a 70 ms. No son motores distintos en cada punto de trabajo: es la
fricción de Coulomb, que funciona como una zona muerta de $R\tau_c/K_t \approx 0{,}5$ V. Un único modelo lineal no la
reproduce; el modelo físico con $\tau_c$ sí.

![Curva estática, modelos locales por escalón y parámetros físicos de cada motor](figuras/p00_parametros_3.png)

**Validación cruzada con el chirp.** Los parámetros se ajustaron solo con los escalones. El chirp, de 400 s, es un ensayo distinto.
Con el modelo de cada motor el error en velocidad es de 0,26 a 0,36 rad/s. Si se usa el modelo medio para todos, el de M1
sube a 0,45 rad/s.

![Chirp: medida y modelo de cada motor](figuras/p00_parametros_4.png)

![Misma entrada, cuatro motores: la diferencia se ve sobre todo a alta velocidad](figuras/p00_parametros_5.png)

En la simulación del robot (p07 y p08), cada rueda lleva un motor con sus parámetros, asignados FL = M1, FR = M2,
RL = M3 y RR = M4 a falta de saber cuál es cuál. Con la misma tensión, las ruedas no giran igual. El PI de rueda
compensa la diferencia y lo que no compensa del todo aparece como parte del error de ejecución de rueda que acota el análisis de
alcanzabilidad.

### Límites de par

La curva par-velocidad muestra el primer límite importante: **el driver limita más que el motor**. Con
1,2 A continuos, el TB6612 deja unos 0,5 N·m, frente a los 2,6 N·m de bloqueo del motor.

![Par máximo en el eje de salida según la velocidad](figuras/p00_parametros_1.png)

## 2. Cinemática (`p01`)

El rodillo de cada rueda solo transmite fuerza perpendicular a su eje, que está a 45°. Imponer que no
deslice en esa dirección da la cinemática inversa

$$
\omega = \frac{1}{r} J \nu, \qquad
J = \begin{bmatrix} 1 & -1 & -L \\ 1 & 1 & L \\ 1 & 1 & -L \\ 1 & -1 & L \end{bmatrix}.
$$

Hay cuatro ecuaciones y tres incógnitas. La cinemática directa (odometría) es la solución por mínimos cuadrados,
$\nu = r J^{+}\omega$. La combinación $[-1, -1, 1, 1]$ de velocidades de rueda está en el espacio nulo de $J^\top$:
no mueve el robot y, si aparece, significa que las ruedas se están peleando entre sí y deslizan.
Como $J^\top J = \mathrm{diag}(4, 4, 4L^2)$, los tres ejes están desacoplados.

Un robot holonómico puede trasladarse en línea recta mientras gira. Para ello, la velocidad en ejes del cuerpo
tiene que girar en sentido contrario: $\nu_{xy} = R(\theta)^\top v_{mundo}$.

![Trasladar y girar a la vez; odometría con encoders de 4480 cuentas por vuelta](figuras/p01_cinematica_1.png)

La cuantización del encoder no se acumula: las diferencias de cuentas se suman y se cancelan entre sí (telescopan). La deriva
real de la odometría viene del deslizamiento.

## 3. Saturación: del motor a la cinemática (`p02`)

### 3.1 Tres límites

| Límite | Condición | Qué limita |
| --- | --- | --- |
| Tensión | $\lvert u\rvert \le V_{bus}$ | La velocidad de rueda: $\lvert\omega\rvert \le \omega_{max} = (V_{bus} - R\tau_c/K_t)/K_e \approx 16{,}7$ rad/s |
| Corriente | $\lvert u - K_e\omega\rvert \le R\,I_{max}$ | El par y la aceleración (es una banda de solo 2,8 V con 1,2 A) |
| Tracción | $\lvert f_i\rvert \le \mu N$ | La aceleración, por deslizamiento |

En la referencia solo se usa el 90 % de $\omega_{max}$, para que el PI de rueda tenga tensión para corregir.

### 3.2 El octaedro de velocidades

Como cada fila de $J$ es una combinación de signos de $v_x, v_y, L\omega_z$, la condición $\lvert\omega_i\rvert\le\omega_{max}$
para las cuatro ruedas equivale a

$$
\Omega = \{\nu : \lvert v_x\rvert + \lvert v_y\rvert + L\lvert\omega_z\rvert \le r\,\omega_{max}\},
$$

un **octaedro** en el espacio $(v_x, v_y, \omega_z)$. Con los parámetros reales, el robot llega a 0,75 m/s adelante o
de lado, a 0,53 m/s en diagonal (el 71 %) y a 2,5 rad/s de giro. Además, girar resta rapidez: cada rad/s de giro quita
0,30 m/s a la traslación.

![Octaedro de velocidades del cuerpo y rapidez máxima según la dirección](figuras/p02_saturacion_1.png)

### 3.3 Recortar o escalar

Cuando la orden no cabe en $\Omega$, hay dos formas de hacerla caber:

- **Recortar** cada rueda a $\pm\omega_{max}$ por separado. Es lo que pasa si se deja actuar al PWM. Cambia la dirección del
  movimiento (hasta 16°) y la curvatura, y deja $\omega$ fuera de la imagen de $J$, así que las ruedas deslizan.
- **Escalar** las cuatro por el mismo factor $k \le 1$. Conserva la dirección y la curvatura. Es lo que hace el firmware
  (`MecanumKinematics::limit`).

![Mismo comando con recorte y con escalado, y error de dirección del recorte](figuras/p02_saturacion_2.png)

### 3.4 Batería, corriente y aceleración

Sin el convertidor buck-boost, el octaedro encoge con la batería: con 2S pierde un 23 % entre 8,4 V y 6,6 V. El límite
de corriente es una banda de tensión alrededor de la fuerza contraelectromotriz, y el conjunto de
aceleraciones alcanzables es un **zonotopo**, la imagen lineal de la caja de pares.

![Banda de tensión admisible por límite de corriente y aceleraciones alcanzables](figuras/p02_saturacion_3.png)

![Aceleraciones alcanzables por par motor y por tracción](figuras/p02_saturacion_4.png)

Un dato llamativo: la inercia del rotor reflejada por la reductora 70:1 equivale a unos **13 kg** de masa en
traslación, más que los 4,4 kg del robot.

## 4. Modelo dinámico (`p03`)

Hay tres niveles de modelo (`lib/robot_rhs.m`):

1. **Cinemático.** La rueda gira a lo que se le pide.
2. **Dinámico sin deslizamiento** (Lagrange con cuasi-velocidades):
   $$
   \Big(M_b + \frac{J}{r^2}J^\top J\Big)\dot\nu = \frac{1}{r}J^\top\tau + \begin{bmatrix} m\omega_z v_y \\ -m\omega_z v_x \\ 0\end{bmatrix},
   \qquad \omega = \frac{1}{r}J\nu .
   $$
3. **Dinámico con deslizamiento.** Cada rodillo transmite $f_i = \mu N \tanh(s_i/\varepsilon)$, donde
   $s_i = (J_i\nu - r\omega_i)/\sqrt2$ es la velocidad de deslizamiento:
   $$
   M_b\dot\nu = -\tfrac{1}{\sqrt2}J^\top f + \ldots, \qquad J\,\dot\omega_i = \tau_i + \tfrac{r}{\sqrt2} f_i .
   $$

Si se desprecian $L_m$, la fricción y Coriolis, se obtiene el modelo lineal de `docs/modelo_y_estimacion.md` (sección 3.3), con constantes
de tiempo de **72 ms** en $v_x, v_y$ y **58 ms** en $\omega_z$.

![Escalón de 6 V: los cuatro modelos casi coinciden](figuras/p03_dinamica_1.png)

Con un escalón brusco a 12 V la rueda gira más deprisa de lo que avanza el robot (deslizamiento de hasta 0,33 m/s)
y la corriente pasa de 3,7 A. Hace falta limitar la aceleración.

![Escalón de 12 V: deslizamiento y pico de corriente](figuras/p03_dinamica_2.png)

## 5. Control de velocidad de rueda (`p04`)

El lazo del Arduino (40 Hz). Si se desprecia $L_m$, la planta es un primer orden,
$\dot\omega = -a\,\omega + b_u u$, con $a = K_tK_e/(RJ)$ y $b_u = K_t/(RJ)$.

**Control de 2 grados de libertad.** La prealimentación $u_{ff} = K_e\omega_{ref} + R\tau_c/K_t\,\mathrm{sign}(\omega_{ref})$
ya lleva la rueda a la velocidad pedida. El PI solo corrige lo que el modelo no explica. Por eso los polos
se colocan muy separados: $(s + 30)(s + 1)$. Si se diseña como un PI clásico ($\omega_n = 12$, $\zeta = 0{,}9$), el
integrador se carga durante la subida que ya hace la prealimentación y la rueda se pasa un 35 %.

**Antiwindup.** Si la referencia es imposible, el integrador sigue acumulando error. La integración
condicional o el retrocálculo lo evitan.

![Windup y antiwindup con una referencia imposible de 20 rad/s](figuras/p04_pi_rueda_1.png)

**Límite de corriente.** Mantener $u$ en la banda $K_e\omega \pm R I_{max}$ limita la corriente y la aceleración.

![Escalón con distintos límites de corriente](figuras/p04_pi_rueda_2.png)

**El controlador del firmware.** `wheel_controller.h` implementa $u = E_d(z)e + A_d(z)u_{sat}[k-1]$. Sin saturar, eso es
un PI incremental, $C(z) = (0{,}1 - 0{,}06586z^{-1})/(1 - z^{-1})$, con antiwindup implícito porque realimenta la tensión ya
saturada. Pero no tiene prealimentación, y su polo dominante en 0,951 da una constante de tiempo de **unos 0,5 s**.

![Controlador del firmware frente al PI clásico y al PI 2GDL](figuras/p04_pi_rueda_3.png)

## 6. Seguimiento de trayectoria con Lyapunov (`p05`)

El error se expresa en ejes del robot: $e = R(\theta)^\top(p_r - p)$, $e_\theta = \theta_r - \theta$. La ley de control es

$$
\nu = \underbrace{\begin{bmatrix} R(\theta)^\top \dot p_r \\ \dot\theta_r\end{bmatrix}}_{\text{prealimentación}} + K\begin{bmatrix} e \\ e_\theta \end{bmatrix},
\qquad K = \mathrm{diag}(k_x, k_y, k_\theta) \succ 0 .
$$

Con $V = \tfrac12(\lVert e\rVert^2 + e_\theta^2)$ y $S$ antisimétrica ($e^\top S e = 0$):

$$
\dot e = -\omega_z S e - K_{xy} e,\quad \dot e_\theta = -k_\theta e_\theta
\;\Rightarrow\; \dot V = -[e; e_\theta]^\top K [e; e_\theta] < 0 ,
$$

lo que da estabilidad exponencial global… **si no hay saturación**.

**Reparto del octaedro.** La prealimentación se escala, conservando su dirección, para que quepa en $\rho\,\Omega$,
y la realimentación para que quepa en $(1-\rho)\,\Omega$. Por convexidad, $\nu \in \Omega$ y nunca satura. Como la realimentación
escalada es $\alpha(e)Ke$ con $\alpha > 0$, se cumple $\dot V = -\alpha(e)\,[e;e_\theta]^\top K[e;e_\theta] < 0$: la demostración sigue
valiendo con entradas acotadas.

**Escalado temporal.** Si la referencia no cabe ni en $\rho\,\Omega$, se ralentiza su reloj ($\dot\tau = \alpha_{ff}$). El robot
recorre el mismo camino, más despacio.

![Arranque desplazado con trayectoria factible: V(t) decrece](figuras/p05_lyapunov_1.png)

Con un ocho imposible (el 225 % del octaedro), las variantes ingenuas se separan del camino entre 9 y 12 cm de media.
Con escalado temporal el error medio es de unos 2 mm.

![Cuatro formas de saturar con una referencia imposible](figuras/p05_lyapunov_2.png)

## 7. Control predictivo (`p06`)

Modelo de predicción en el mundo: $z_{k+1} = z_k + T_m v_k$, que es lineal y exacto para un robot holonómico. Las
restricciones son las reales:

$$
A\,R_b(\theta_{r,k})^\top v_k \le b \quad(\text{octaedro}), \qquad \lvert v_k - v_{k-1}\rvert \le a_{max}T_m \quad(\text{aceleración}),
$$

y el coste es
$\sum \lVert z_k - z_{r,k}\rVert_Q^2 + \lVert v_k - v_{r,k}\rVert_R^2 + \lVert v_k - v_{k-1}\rVert_S^2$. Se resuelve un QP (`quadprog`)
cada 50 ms con horizonte de 1 s.

Frente al Lyapunov, el MPC ve la curva que viene y respeta la aceleración de forma explícita: corrige el arranque en
1 s, y el Lyapunov con reparto tarda 5 s. Con una referencia imposible acorta el ocho para no quedarse atrás en el
tiempo, que es lo óptimo para *su* coste. Si lo que importa es el camino, hay que liberar el tiempo
(MPC de seguimiento de camino).

![MPC frente a Lyapunov en el arranque](figuras/p06_mpc_1.png)

![MPC con referencia imposible: usa el octaedro hasta el borde](figuras/p06_mpc_2.png)

## 8. Análisis de alcanzabilidad (`p07`)

Un **zonotopo** $Z = \{c + G\xi : \lVert\xi\rVert_\infty \le 1\}$ es cerrado frente a aplicaciones lineales y frente a la
suma de Minkowski. Eso basta para propagar sistemas lineales con perturbación acotada:
$\mathcal R_{k+1} = A\mathcal R_k \oplus \mathcal W$ (`lib/zono_*.m`, sin toolboxes).

1. **¿A dónde llega el robot en $T$ segundos?** Sin girar, a $T\,\Omega_{xy}$ (un rombo). Girando primero para orientar el
   eje rápido llega más lejos en diagonal a partir de $T \approx 1{,}1$ s.
2. **Tubo de error.** Si cada rueda se equivoca como mucho $\delta$, el error de seguimiento con Lyapunov queda dentro de
   un zonotopo invariante. Con $\delta = 0{,}5$ rad/s la cota es de 17 mm. Con el modelo completo (deslizamiento y
   motores distintos), el error real es de unos 9 mm.
3. **¿Cuánto reservar a la realimentación?** La función soporte de $K\mathcal E$ sobre cada cara del octaedro dice qué
   fracción necesita la realimentación. Sale un 10 % en régimen y un 27 % con un error inicial de 5 cm y 5°, así que
   $\rho \approx 0{,}73$–$0{,}9$. Es la misma idea que el *tube MPC*.

![Conjunto de posiciones alcanzables en 1 s](figuras/p07_alcanzabilidad_1.png)

![Tubo de error con zonotopos frente a Monte Carlo](figuras/p07_alcanzabilidad_2.png)

![Error con el modelo completo frente a la cota del tubo](figuras/p07_alcanzabilidad_3.png)

## 9. Ejemplo completo (`p08`)

La cadena completa con los efectos reales: motores con su $K_e$ y su fricción, deslizamiento ($\mu = 0{,}3$), PI 2GDL a
40 Hz con antiwindup y límite de corriente, PWM de 12 bits, encoders y odometría. La referencia es un ocho de 12 s,
que usa el 150 % del octaedro.

![Trayectorias con Lyapunov y MPC, con realimentación de la pose verdadera o de la odometría](figuras/p08_ejemplo_completo_1.png)

![Ruedas, tensiones, corrientes y deslizamiento](figuras/p08_ejemplo_completo_2.png)

![Error y reloj de la referencia](figuras/p08_ejemplo_completo_3.png)

La conclusión más práctica: **si se realimenta con la odometría, el controlador sigue muy bien… a la odometría**.
El deslizamiento hace que la pose verdadera derive sin que nada lo detecte. Hacen falta una IMU, una medida absoluta y el
filtro de Kalman de `docs/modelo_y_estimacion.md`.

## 10. Lyapunov y funciones barrera (`p09`)

La estabilidad de Lyapunov desde cero, las CLF y las funciones barrera de control (CBF) aplicadas a esquivar obstáculos con este robot tienen su propio capítulo: [LYAPUNOV_CBF.md](LYAPUNOV_CBF.md).
