# Lyapunov y funciones barrera

Este capítulo explica dos ideas que van juntas: las **funciones de Lyapunov**, que sirven para demostrar que un sistema *llega* adonde queremos, y las **funciones barrera de control** (CBF, *Control Barrier Functions*), que sirven para demostrar que *nunca entra* donde no queremos. Empieza por la intuición, pasa por las definiciones y termina con un controlador que esquiva obstáculos con el robot real, sus saturaciones y sus motores.

Todo lo que aparece se puede reproducir con `p09_lyapunov_cbf.m` (librería: `lib/ctrl_clf_cbf.m`, `lib/filtro_cbf.m`). Antes conviene haber leído las secciones del octaedro de saturación (`p02`), Lyapunov (`p05`) y alcanzabilidad (`p07`) de la guía de MATLAB.

## Intuición: energía y vallas

Piensa en una canica dentro de un cuenco. No hace falta resolver ninguna ecuación para saber que acaba en el fondo: su energía solo puede bajar, y el único punto donde deja de bajar es el fondo. Esa es la idea de Lyapunov: **buscar una magnitud parecida a la energía que no pueda crecer**. Si la encuentras, has demostrado la estabilidad sin calcular la trayectoria.

Ahora piensa en un perro dentro de un jardín con valla. La valla no le dice adónde ir; solo le impide salir. Para eso basta con una regla local: *cuando estés pegado a la valla, no te muevas hacia fuera*. Esa es la idea de las barreras: **una magnitud $h$ que vale positivo dentro del jardín, cero en la valla y negativo fuera, y que nunca puede cruzar el cero**.

Las dos ideas son simétricas:

| | Lyapunov $V$ | Barrera $h$ |
| --- | --- | --- |
| Qué garantiza | Llegar (estabilidad, *liveness*) | No salir (seguridad, *safety*) |
| Condición | $V$ decrece: $\dot V \le -\gamma V$ | $h$ no cruza el cero: $\dot h \ge -\alpha h$ |
| Dónde actúa | En todas partes | Sobre todo cerca del borde |
| En control | CLF (*Control Lyapunov Function*) | CBF (*Control Barrier Function*) |

Cuando las dos chocan (el objetivo está detrás de un obstáculo) se da prioridad a la seguridad. Eso se resuelve con un pequeño problema de optimización en cada periodo de control.

## Estabilidad de Lyapunov

### Definiciones

Sea $\dot x = f(x)$ con un equilibrio en $x = 0$ ($f(0) = 0$).

- **Estable** (en el sentido de Lyapunov): si empiezas cerca, te quedas cerca. Para todo $\varepsilon > 0$ existe $\delta > 0$ tal que $\lVert x(0)\rVert < \delta \Rightarrow \lVert x(t)\rVert < \varepsilon$ para todo $t \ge 0$.
- **Asintóticamente estable**: estable y además $x(t) \to 0$.
- **Exponencialmente estable**: $\lVert x(t)\rVert \le c\,\lVert x(0)\rVert\,e^{-\lambda t}$ con $c, \lambda > 0$.
- **Global**: lo anterior vale para cualquier $x(0)$, no solo cerca.

### El teorema

Si existe una función $V(x)$ tal que

1. $V(0) = 0$ y $V(x) > 0$ para $x \ne 0$ (definida positiva: "tiene forma de cuenco"),
2. $\dot V(x) = \nabla V(x)^\top f(x) \le 0$ (no crece a lo largo de las trayectorias),

entonces el origen es estable. Si además $\dot V < 0$ para $x \ne 0$, es asintóticamente estable. Si $V$ crece sin límite cuando $\lVert x\rVert \to \infty$ (radialmente no acotada), la estabilidad es global. Y si existen constantes con $k_1\lVert x\rVert^2 \le V \le k_2\lVert x\rVert^2$ y $\dot V \le -\gamma V$, es exponencial: $V(t) \le V(0)\,e^{-\gamma t}$.

Lo importante: $\dot V$ se calcula **sin resolver la ecuación diferencial**, solo con $f$.

**LaSalle.** A veces solo se consigue $\dot V \le 0$ (por ejemplo, con rozamiento que solo actúa en algunas variables). El principio de invariancia de LaSalle dice que entonces el sistema acaba en el mayor conjunto invariante dentro de $\{\dot V = 0\}$. Si ese conjunto es solo el origen, hay estabilidad asintótica igualmente.

### Ejemplo: el error de seguimiento del robot

En `p05` el error en ejes del robot cumple $\dot e = -k\,e - \omega_z S e$, con $S$ antisimétrica. El término $\omega_z S e$ hace **girar** el error porque el robot gira mientras corrige. Con $V = \tfrac12\lVert e\rVert^2$:

$$
\dot V = e^\top \dot e = -k\lVert e\rVert^2 - \omega_z\, \underbrace{e^\top S e}_{=0} = -2kV
\quad\Rightarrow\quad V(t) = V(0)\,e^{-2kt}.
$$

El giro desaparece de la cuenta porque una rotación no cambia la longitud. En la figura, las trayectorias del error hacen espirales, pero **cruzan siempre las curvas de nivel de $V$ hacia dentro**. Eso es exactamente lo que dice $\dot V < 0$.

![Izquierda: curvas de nivel de V y trayectorias del error (espirales). Derecha: V muestreada a 40 Hz para varias ganancias](figuras/p09_lyapunov_cbf_1.png)

### Tiempo discreto

El controlador corre a 40 Hz ($T_s = 25$ ms), no en continuo. Con Euler, $e_{k+1} = (1 - kT_s)\,e_k$ y

$$
V_{k+1} = (1 - kT_s)^2\, V_k ,
$$

que decrece solo si $0 < kT_s < 2$. A 40 Hz eso significa $k < 80\ \mathrm{s^{-1}}$. La versión discreta de Lyapunov es $V_{k+1} - V_k < 0$ y **limita la ganancia**: con $kT_s = 2{,}1$ (curva morada) el error crece en cada muestra. En `p05` se usa $k = 1{,}5$ ($kT_s = 0{,}04$), muy lejos del límite. Con la rueda no pasa lo mismo: allí el lazo es rápido y el muestreo sí importa (`p04`).

## Funciones de Lyapunov de control (CLF)

Hasta aquí $V$ servía para *analizar* un controlador ya diseñado. En control se le da la vuelta: se elige $V$ y se busca la entrada que la hace bajar.

El robot visto desde el mundo es un integrador: $\dot p = v$, con $p = [X, Y, \theta]$ y $v$ la velocidad en el mundo ($v = R(\theta)\,\nu$). Es un sistema **afín en el control**, $\dot x = f(x) + g(x)u$, con $f = 0$ y $g = I$.

$V$ es una **CLF** si en cada estado existe alguna entrada admisible que la hace decrecer:

$$
\inf_{u \in U}\; \big[ L_fV(x) + L_gV(x)\,u \big] \le -\gamma V(x),
\qquad L_fV = \nabla V^\top f,\; L_gV = \nabla V^\top g .
$$

Con $V = \tfrac12 e^\top W e$ y $e = p_{\text{meta}} - p$ queda $\dot V = -e^\top W v$: basta con moverse *hacia* la meta.

### CLF-QP: la estabilidad como restricción

En lugar de una fórmula cerrada ($v = Ke$, o la fórmula de Sontag), se puede pedir la condición de Lyapunov como **restricción** y dejar que un optimizador elija la entrada más barata que la cumple:

$$
\begin{aligned}
\min_{v,\,d}\quad & \lVert v\rVert^2 + p_d\, d^2\\
\text{s.a.}\quad & -e^\top W v \le -\gamma V + d && \text{(CLF, relajada con } d \ge 0)\\
& A\,R(\theta)^\top v \le b && \text{(octaedro de saturación de } p02)
\end{aligned}
$$

Es un QP pequeño (4 variables) que `quadprog` resuelve en pocos milisegundos. Sin saturación, la solución es la velocidad de **mínima norma** que hace $\dot V = -\gamma V$ exacto. La holgura $d$ existe porque a veces es imposible bajar $V$ al ritmo $\gamma$ sin salirse del octaedro. Con $d$ el QP nunca falla: cuando no hay más remedio, la estabilidad se cumple "lo que se pueda". Con $p_d$ grande ($10^4$), $d$ solo aparece cuando hace falta.

![CLF-QP frente al controlador de p05 para ir a (2 m, 1 m, 90°)](figuras/p09_lyapunov_cbf_2.png)

En el robot, partiendo a 2,2 m de la meta, los dos llegan casi igual ($V < 10^{-3}$ en 5,2 s y 5,5 s). La holgura es positiva durante los primeros 4 s: es el tramo en el que el robot va saturado y no puede bajar $V$ a ritmo $\gamma = 3$. **La saturación manda**, y ningún controlador puede ir más rápido que el octaedro. La ventaja del CLF-QP no está en llegar antes, sino en que se le pueden **añadir más restricciones**, como las de seguridad.

## Funciones barrera de control (CBF)

### Conjunto seguro e invariancia

Se define el conjunto seguro como la región donde una función es no negativa:

$$
\mathcal C = \{\, x : h(x) \ge 0 \,\}, \qquad \partial\mathcal C = \{\, h = 0 \,\}.
$$

$\mathcal C$ es **invariante hacia delante** si, empezando dentro, nunca se sale. El teorema de Nagumo lo caracteriza de forma geométrica: en el borde, la velocidad no puede apuntar hacia fuera ($\dot h \ge 0$ cuando $h = 0$). Pero esa condición solo actúa en el borde, y un controlador que solo frena justo en la valla es brusco y frágil.

La condición de CBF la extiende a todo el conjunto de forma suave:

$$
\dot h(x, u) \;\ge\; -\alpha\big(h(x)\big),
$$

con $\alpha$ de **clase $\mathcal K$** (continua, creciente, $\alpha(0) = 0$). Aquí se usa la lineal $\alpha(h) = \alpha\, h$. Lejos del borde ($h$ grande) casi no restringe nada. Cerca del borde solo permite acercarse cada vez más despacio. Por comparación con $\dot y = -\alpha y$, se cumple $h(t) \ge h(0)\,e^{-\alpha t} \ge 0$: **$h$ puede acercarse a cero, pero nunca cruzarlo**.

$h$ es una **CBF** si en cada estado existe alguna entrada admisible que cumple esa condición:

$$
\sup_{u \in U}\; \big[ L_f h(x) + L_g h(x)\,u \big] \ge -\alpha\, h(x).
$$

### Obstáculos circulares

El robot se envuelve en un círculo de radio $r_{\text{rob}} = \sqrt{(l_x+0{,}04)^2 + (l_y+0{,}03)^2} = 0{,}26$ m. Para un obstáculo de centro $c$ y radio $R$, el centro del robot no debe entrar en un círculo de radio $D = R + r_{\text{rob}} + m$ ($m$ es un margen):

$$
h = \lVert p_{xy} - c\rVert^2 - D^2,
\qquad
\dot h = 2\,(p_{xy} - c)^\top v_{xy} \;\ge\; -\alpha\, h .
$$

La restricción es **lineal en $v$**, así que cabe en un QP. Si se llama $\delta$ a la holgura (distancia libre al borde), cerca del borde $h \approx 2D\,\delta$ y la condición dice algo muy intuitivo: **la velocidad de acercamiento no puede pasar de $\alpha\,\delta$**.

### Filtro de seguridad

La forma más útil en la práctica es un **filtro**: cualquier controlador nominal (Lyapunov, MPC, un joystick, el `cmd_vel` de Nav2) propone $v_{\text{nom}}$, y el filtro lo cambia lo mínimo para que sea seguro y quepa en el octaedro:

$$
\begin{aligned}
\min_{v}\quad & \lVert v - v_{\text{nom}}\rVert^2\\
\text{s.a.}\quad & 2\,(p_{xy} - c_i)^\top v_{xy} \ge -\alpha\, h_i \quad \forall i\\
& A\,R(\theta)^\top v \le b
\end{aligned}
$$

Si $v_{\text{nom}}$ ya es seguro, el filtro no hace nada.

![Filtro CBF con dos obstáculos y tres valores de α. Derecha: distancia libre al obstáculo más cercano](figuras/p09_lyapunov_cbf_3.png)

Con el robot yendo de (0, 0) a (3 m, 0) entre dos obstáculos:

| | Holgura mínima | Llega a la meta en |
| --- | --- | --- |
| Sin filtro | −312 mm (choca) | — |
| CBF, $\alpha = 0{,}5$ | 39,7 mm | no llega en 8 s |
| CBF, $\alpha = 2$ | 29,1 mm | 7,6 s |
| CBF, $\alpha = 8$ | 20,6 mm (el margen era 20 mm) | 7,1 s |

$\alpha$ es el **mando de prudencia**. Con $\alpha$ pequeño el robot frena pronto y rodea lejos, pero tarda mucho. Con $\alpha$ grande apura hasta el margen y solo frena al final. Ninguno de los tres choca: la garantía es la misma, lo que cambia es la forma de cumplirla.

### Factibilidad con saturación

Un QP con restricciones puede no tener solución. En este caso siempre la tiene, porque **$v = 0$ cumple todas las restricciones**:

- el octaedro contiene el origen ($A \cdot 0 = 0 \le b$);
- cada CBF queda $0 \ge -\alpha h_i$, que se cumple porque $h_i \ge 0$ dentro del conjunto seguro.

Así que la saturación de los motores nunca rompe la seguridad: en el peor caso el robot se para. Este argumento depende de que el robot **pueda pararse al instante**, porque el modelo es un integrador. Cuando eso deja de ser verdad (más abajo) aparecen los problemas.

En el CLF-CBF-QP completo (CLF + CBF + octaedro), la CLF lleva holgura y las CBF no. Así, cuando las dos chocan, cede la estabilidad y nunca la seguridad.

### Bloqueos: seguridad no es llegar

Las CBF garantizan **no chocar**, no **llegar**. Si la meta está justo detrás de un obstáculo y en línea con él, el nominal empuja hacia delante, la barrera frena en la misma dirección y el resultado es $v = 0$: un **equilibrio no deseado**. El robot se queda parado a 1,88 m de la meta, perfectamente seguro.

![Bloqueo y cómo romperlo con un término tangencial](figuras/p09_lyapunov_cbf_4.png)

El remedio de `lib/nominal_con_rodeo.m` es sencillo: cerca del obstáculo se añade al nominal una componente tangencial que rompe la simetría, y el robot llega a 1 mm de la meta. En un sistema real esto lo resuelve el **planificador** (Nav2 calcula un camino que rodea), y la CBF queda como red de seguridad por debajo.

## Del modelo cinemático al robot real

Todo lo anterior supone que el robot hace exactamente la velocidad que se le pide. El robot real no:

1. Las ruedas tardan en alcanzar la referencia (unos 35 ms con el PI 2GDL de `p04`, unos 0,5 s con el controlador actual del firmware).
2. El control va a 40 Hz: entre muestras la orden no cambia.
3. Los rodillos deslizan, y los motores tienen límite de par y de corriente.

Por eso la sección 6 de `p09` repite la prueba con el modelo completo de `p08`: los cuatro motores con sus parámetros identificados, PI de rueda con límite de corriente y deslizamiento.

![CBF con el modelo completo: holgura real según α y el margen](figuras/p09_lyapunov_cbf_5.png)

| Caso (modelo completo) | Holgura mínima real |
| --- | --- |
| $\alpha = 8$, sin margen | **−54 mm (choca)** |
| $\alpha = 8$, margen 17 mm (tubo de `p07`) | **−37 mm (choca)** |
| $\alpha = 2$, sin margen | +21 mm |
| $\alpha = 2$, margen 17 mm | +36 mm |

La conclusión es importante: **con $\alpha$ grande, el margen no basta**. El motivo es físico. La CBF cinemática deja acercarse a una velocidad de hasta $\alpha\,\delta$. A la velocidad máxima $v_{\max}$, el robot empieza a frenar cuando $\delta \approx v_{\max}/\alpha$ y debe hacerlo con una deceleración de orden $\alpha\, v_{\max}$. Pero las ruedas no pueden dar más de $a_{\max} \approx \mu g$ sin patinar. De ahí sale una regla práctica:

$$
\alpha \;\lesssim\; \frac{a_{\max}}{v_{\max}} = \frac{0{,}3 \cdot 9{,}81}{0{,}75} \approx 3{,}9\ \mathrm{s^{-1}} .
$$

Hay una segunda forma de verlo, con el retraso. Si la velocidad real llega con un retraso $\tau$ (rueda más muestreo, unos 50–60 ms), la holgura cumple aproximadamente $\dot\delta = -\alpha\,\delta(t - \tau)$. Esta ecuación con retardo solo evita oscilar, y por tanto cruzar el cero, si $\alpha\tau \le 1/e \approx 0{,}37$. Con $\alpha = 8$ y $\tau \approx 0{,}06$ s, $\alpha\tau \approx 0{,}48$: el robot rebota contra la barrera y la atraviesa. Con $\alpha = 2$, $\alpha\tau \approx 0{,}12$: va sobrado.

Cuando se cumple la regla, el error de ejecución sí es pequeño, y entonces sirve el resultado de alcanzabilidad de `p07`: el tubo de error (17 mm con 0,5 rad/s de error por rueda) se suma al radio como margen $m$, y la garantía cinemática pasa al robot real.

**Grado relativo.** Si se quisiera un $\alpha$ más agresivo, habría que modelar la aceleración. Entonces $h$ depende de la posición y la entrada es una aceleración, así que $\dot h$ no contiene la entrada: $h$ tiene **grado relativo 2**. Las soluciones conocidas son las CBF de orden superior (HOCBF, *exponential CBF*), que imponen $\ddot h + \alpha_1\dot h + \alpha_0 h \ge 0$, o meter la distancia de frenado en $h$, por ejemplo $h = \delta - v_{\text{acerc}}^2/(2a_{\max})$. Para este robot, con un $\alpha$ moderado y el margen del tubo, la versión cinemática es suficiente.

## Resumen y receta para el robot

1. **Lyapunov** demuestra que un controlador llega, sin resolver las ecuaciones: basta con $V > 0$ y $\dot V < 0$. En discreto, además, limita la ganancia ($kT_s < 2$).
2. **CLF-QP**: la condición de Lyapunov se pide como restricción blanda (con holgura) en un QP que también respeta el octaedro de saturación.
3. **CBF**: $\dot h \ge -\alpha h$ mantiene el robot dentro del conjunto seguro. Con el robot como integrador, las restricciones son lineales en $v$.
4. **Filtro de seguridad**: se cambia lo mínimo el `cmd_vel` de cualquier controlador. El QP siempre es factible porque $v = 0$ es seguro.
5. **Límites**: las CBF no garantizan llegar (bloqueos), y el modelo cinemático solo vale si $\alpha \lesssim a_{\max}/v_{\max}$ (unos 4 s⁻¹ aquí). Usa $\alpha \approx 2$ y un margen igual al tubo de `p07`.

Para llevarlo al robot, el sitio natural es un nodo de ROS 2 entre Nav2 (o el joystick) y `mecanum_drive_controller`. Ese nodo leería los obstáculos del lidar, resolvería este QP a 20–40 Hz y publicaría el `cmd_vel` filtrado. Con varios obstáculos del lidar, cada punto cercano (o cada segmento) aporta una restricción lineal más.

### Para seguir leyendo

- H. K. Khalil, *Nonlinear Systems*, cap. 4 (Lyapunov) y 14 (diseño con Lyapunov).
- A. D. Ames, S. Coogan, M. Egerstedt, G. Notomista, K. Sreenath y P. Tabuada, "Control Barrier Functions: Theory and Applications", *European Control Conference*, 2019.
- A. D. Ames, X. Xu, J. W. Grizzle y P. Tabuada, "Control Barrier Function Based Quadratic Programs for Safety Critical Systems", *IEEE TAC*, 2017.
- W. Xiao y C. Belta, "High-Order Control Barrier Functions", *IEEE TAC*, 2022.
