# Identificación de los parámetros de un motor DC para un modelo matemático en espacio de estados.

El próposito de esta entrada es la obtención del módelo matemático y los párametros de un motor de corriente continua (DC)**(\*)**. Una parte de estos parámetros se obtiene mediante la hoja de datos del fabricante (datasheet) y por otra parte, mediante datos empíricos, sirviendo para ajustar parámetros no conocibles a através del "datasheet" y, estos resultados se puede emplear como la validación del módelo. Este módelo puede ser más o menos complejo, ya sea con reductora o sin reductora, con carga y sin carga adicional en el eje rígido. Recordad que un módelo es una aproximación ya sea para diseñar un controlador o un observador del estado.

**(\*) Las abreviaturas están en inglés.**

## Módelo físico

![1](img/1_Motor_DC_Model.png)
**Figura 1 - Módelo físico - Mecánico y Eléctrico**

**Traducción de:
ECE 758: Control System Implementation Laboratory
Lab 2: Modeling and System Identification
Rotary Electrodynamics of a DC Motor: Motor as Mechanical Capacitor
Referencia [4] - PDF 4.3 y Referencia [1]**

El sistema de la figura 1 es un modelo lineal con un motor DC con una carga estáticas y ejes rígidos. En el modelo podemos encontrar los siguientes parámetros:

- <img src="https://render.githubusercontent.com/render/math?math=R_{m}\,[H]"> es la resistencia de entrada equivalente del motor (p.ej. el cable en las bobinas del inducido del motor).
- <img src="https://render.githubusercontent.com/render/math?math=L_{a}\,[Ohm]"> es la inductancia de las bobinas del inducido del motor.
- <img src="https://render.githubusercontent.com/render/math?math=i_{m}\,[A]"> es la corriente a través del motor. Debido a que el motor está en serie con todos los demás componentes eléctricos, esta corriente se comparte entre todos los componentes.
- <img src="https://render.githubusercontent.com/render/math?math=v_{m}\,[V]"> es el voltaje en el motor. Como veremos, cuando el motor está conectado a cargas puramente inerciales, la relación <img src="https://render.githubusercontent.com/render/math?math=i_{m}-v_{m}"> coincide con la de un condensador. Es decir, la energía cinética almacenada en inercia rotacional induce un voltaje proporcional, y el par que se integra para incrementar esa energía cinética induce una corriente proporcional.
- <img src="https://render.githubusercontent.com/render/math?math=K_{m}\,[V/(rad/s)]"> es una constante de proporcionalidad ("constante del motor") que relaciona la velocidad del motor <img src="https://render.githubusercontent.com/render/math?math=\omega_{m}"> con el voltaje del motor <img src="https://render.githubusercontent.com/render/math?math=v_{m}"> (la relación es <img src="https://render.githubusercontent.com/render/math?math=v_{m} = K_{m}\omega_{m}">). Porque la energia se conserva, <img src="https://render.githubusercontent.com/render/math?math=\tau_{m} = K_{m}i_{m}">. Esta constante también se conoce como constante de torque <img src="https://render.githubusercontent.com/render/math?math=K_{T}\,[Nm/A]">, dependiendo del modelo, las constantes usadas y las aproximaciones empleadas.
- <img src="https://render.githubusercontent.com/render/math?math=\tau_{m}\,[Nm = (k_g m^2)/s^2]"> es el par que entrega el motor a su eje de salida.
- <img src="https://render.githubusercontent.com/render/math?math=\omega_{m}\,[rad/s]"> es la velocidad angular, es decir, derivada de la posición angular del eje del motor <img src="https://render.githubusercontent.com/render/math?math=\theta_{m}\,[rad]">.
- <img src="https://render.githubusercontent.com/render/math?math=J_{m}\,[k_g m^2]"> es la inercia rotacional del eje de salida del motor. Por tanto, <img src="https://render.githubusercontent.com/render/math?math=\tau_{shaft}\,[Nm]"> es el par adicional requerido para rotar el eje de salida a una aceleración angular <img src="https://render.githubusercontent.com/render/math?math=\dot\omega_{m}\,[rad/s^{2}]">.
- <img src="https://render.githubusercontent.com/render/math?math=K_{g}"> es la relación de transmisión de la caja de cambios interna del motor o del sistema de transmisión. La salida de la caja de cambios gira más lentamente que la entrada, pero se supone que la potencia transmitida a través de ella se conserva perfectamente (en la práctica, hay cierta pérdida por fricción o calor, pero se asume 0).
- <img src="https://render.githubusercontent.com/render/math?math=\omega_{l}\,[rad/s]"> es la velocidad angular, es decir, derivada de la posición angular de la carga <img src="https://render.githubusercontent.com/render/math?math=\theta_{l}\,[rad]">, de la carga inercial giratoria.
- <img src="https://render.githubusercontent.com/render/math?math=J_{l}\,[k_g m^2]"> es la inercia rotacional de la carga (un disco grande o una rueda). Por tanto, <img src="https://render.githubusercontent.com/render/math?math=\tau_{l}\,[Nm]"> es el par adicional necesario para rotar la carga con una aceleración angular <img src="https://render.githubusercontent.com/render/math?math=\dot\omega_{l}\,[rad/s^{2}]">.

Este modelo newtoniano asume algunos componentes perfectamente eficientes y se descuida la fricción **(\*\*)** y la cuantificación digital.

**(\*\*)** Vamos a modelar la fricción de todos los componentes como una única fricción que será proporcional a la velocidad. Obviamente, el valor será diferente si hay o no caja de cambios, pero a efectos prácticos, cuando compras un motor, vendrá con caja de cambios incorporada y será una fricción única, que se oprondrá al giro del motor, a la fuerza motriz, <img src="https://render.githubusercontent.com/render/math?math=K_{e}">.

**En este punto**, vamos a suponer que solo tenemos desde la entrada de voltage hasta el eje de salida **(Motor shaft inertia)**, sin caja de cambios ni masa de carga.

Las bobinas dentro de un motor de corriente continua giran a través de un campo magnético constante. A medida que gira cada bobina, los electrones que contiene se ven obligados a cruzar las líneas del campo magnético, lo que induce una fuerza sobre cada electrón. El campo de fuerza resultante a través de la bobina crea una diferencia energética entre los electrones en los extremos opuestos de la bobina, y esa diferencia energética se observa como un voltaje a través de los cables del motor. Por lo tanto, este voltaje a veces se denomina fuerza electromotriz (EMF) porque es una medida del campo de fuerza generado dentro del motor debido a su movimiento. [4]

En general, el par generado por un motor de corriente continua (DC) es proporcional a la corriente del inducido y la fuerza del campo magnético. En este ejemplo, hasta el momento, el par del motor es proporcional solo a la corriente del inducido <img src="https://render.githubusercontent.com/render/math?math=i_{m}"> por un factor constante <img src="https://render.githubusercontent.com/render/math?math=K_m"> como se muestra en la siguiente ecuación. Esto se conoce como motor controlado por inducido.

<img src="https://render.githubusercontent.com/render/math?math=\tau_m = K_m i_{m}">

La fuerza contraelectromotriz, la fuerza de fricción, <img src="https://render.githubusercontent.com/render/math?math=e">, es proporcional a la velocidad angular del eje por un factor constante <img src="https://render.githubusercontent.com/render/math?math=K_e ">.

<img src="https://render.githubusercontent.com/render/math?math=e = K_{e} \dot{\theta}_m = K_e \omega_{m} ">

~~En unidades SI, el par motor y las constantes de fem inversa son iguales, es decir, <img src="https://render.githubusercontent.com/render/math?math=K_t = K_e">; por lo tanto, usaremos <img src="https://render.githubusercontent.com/render/math?math=K "> para representar tanto la constante de par del motor como la constante de fem inversa.~~ En la referencia [1] se asume este póstura, en este caso no podemos asumirlo, ya que más tarde introduciremos la caja de cambios, que hará que estas constantes no sean "iguales". 

De la figura anterior, podemos derivar las siguientes ecuaciones de gobierno basadas en la segunda ley de Newton y la ley de voltaje de Kirchhoff, añadiendo la fuerza contraelectromotriz, la fuerza de fricción **(\*\*)**.

<img src="https://render.githubusercontent.com/render/math?math={L_{a}\frac{di_{m}}{dt}} %2B {R_{m}i_{m}} = v_{m} - K_e \omega_{m}">

<img src="https://render.githubusercontent.com/render/math?math=\tau_m = K_m i_{m} = \tau_{shaft} %2B \tau_{gm}">

Como no tenemos la caja cambios, el valor de <img src="https://render.githubusercontent.com/render/math?math=\tau_{gm} = 0">.

<img src="https://render.githubusercontent.com/render/math?math=\tau_{shaft} = J_m \dot\omega_{m} %2B b_m\omega_{m}">

- <img src="https://render.githubusercontent.com/render/math?math=b_m\,[Nms]"> is motor viscous friction constant.

Las ecuaciones resultantes son (de momento):

<img src="https://render.githubusercontent.com/render/math?math=J_m \dot\omega_{m} %2B b_m\omega_{m} = K_m i_{m}">

<img src="https://render.githubusercontent.com/render/math?math={L_{a}\frac{di_{m}}{dt}} %2B {R_{m}i_{m}} = v_{m} - K_e \omega_{m} ">

En **espacio de estados** tendríamos las siguienta ecuación:

<img src="https://render.githubusercontent.com/render/math?math=\dot{x} = Ax %2B Bu ">

<!---
$\frac{d}{dt} \begin{bmatrix} \omega_m \\ i_m \end{bmatrix} = \begin{bmatrix} -\frac{b}{J_m} & \frac{K_m}{J_m} \\ -\frac{K_e}{L_a} & -\frac{R_m}{L_a} \end{bmatrix} \begin{bmatrix} \omega_m \\  i_m \end{bmatrix} + \begin{bmatrix} 0 \\  \frac{1}{L_a} \end{bmatrix} v_m$
-->

![](img/SS1.png)

### Incluyendo la caja de cambios

<img src="https://render.githubusercontent.com/render/math?math=\tau_m = K_m i_{m} = "> 

<img src="https://render.githubusercontent.com/render/math?math=\= \tau_{shaft} %2B \tau_{gm} = "> 

<img src="https://render.githubusercontent.com/render/math?math=\= J_m \dot\omega_{m} - b_m\omega_{m} %2B \frac{1}{K_g} J_l \dot\omega_{gl} ="> 

Ahora la fricción se aplica sobre la carga de salida, podríamos añadir más términos de fricción o eliminarlos según podamos hacer más o menos complejo el modelo, por tanto, <img src="https://render.githubusercontent.com/render/math?math=\omega_{m}"> se sustituye por <img src="https://render.githubusercontent.com/render/math?math=\omega_{gm}">,

<img src="https://render.githubusercontent.com/render/math?math=\= J_m \dot\omega_{m} - b_m\omega_{gl} %2B \frac{1}{K_g} J_l \dot\omega_{gl} = "> 

<img src="https://render.githubusercontent.com/render/math?math=\= J_m K_g \dot\omega_{gl} - b_m\omega_{gl} %2B \frac{1}{K_g} J_l \dot\omega_{gl}">

<img src="https://render.githubusercontent.com/render/math?math=\omega = \omega_{gl} \,\,\,\,\,\,\, \omega_{m} = \omega_{gm} ">

**Ecuaciones resultantes**

<img src="https://render.githubusercontent.com/render/math?math=K_m i_{m} = J_m K_g \dot\omega_{gl} - b\omega_{gl} %2B \frac{1}{K_g} J_l \dot\omega_{gl}">

<img src="https://render.githubusercontent.com/render/math?math={L_{a}\frac{di_{m}}{dt}} %2B {R_{m}i_{m}} = v_{m} - K_e \omega_{m} ">


### Modelo final en espacio de estados

Reordenamos términos:

<img src="https://render.githubusercontent.com/render/math?math=\dot\omega = -\frac{b}{K_gJ_m%2B\frac{1}{K_g}J_l} \omega %2B \frac{K_m}{K_gJ_m%2B\frac{1}{K_g}J_l} i_{m}">

<img src="https://render.githubusercontent.com/render/math?math=\frac{di_{m}}{dt} = - \frac{K_e}{L_a} K_g \dot\omega - \frac{R_{m}}{L_a} i_{m} %2B \frac{1}{L_a} v_{m} ">

El resultado es:

![](img/SS2.png)

<!---
$\frac{d}{dt} \begin{bmatrix} \omega \\ i_m \end{bmatrix} = \begin{bmatrix} -\frac{b}{K_gJ_m+\frac{1}{K_g}J_l} & \frac{K_m}{K_gJ_m+\frac{1}{K_g}J_l} \\ -\frac{K_g K_e}{L_a} & -\frac{R_m}{L_a} \end{bmatrix} \begin{bmatrix} \omega \\  i_m \end{bmatrix} + \begin{bmatrix} 0 \\  \frac{1}{L_a} \end{bmatrix} v_m$
-->

**A efectos prácticos el modelo simple anterior, el modelo de la referencia [1], es práctico y más sencillo. Considerar las inercias de los diferentes elementos en un único elemento se puede asumir y seguir teniendo un buen modelo que refleje la realidad. Por tanto, usaremos el modelo más sencillo. Sólo hay que tener en consideración que <img src="https://render.githubusercontent.com/render/math?math=K_t"> y <img src="https://render.githubusercontent.com/render/math?math=K_e"> son diferentes, y más cuando hay una reductora. Serán valores diferentes.**

<img src="https://render.githubusercontent.com/render/math?math=\dot{x} = Ax %2B Bu ">

<!---
$\frac{d}{dt} \begin{bmatrix} \omega_m \\ i_m \end{bmatrix} = \begin{bmatrix} -\frac{b}{J_m} & \frac{K_m}{J_m} \\ -\frac{K_e}{L_a} & -\frac{R_m}{L_a} \end{bmatrix} \begin{bmatrix} \omega_m \\  i_m \end{bmatrix} + \begin{bmatrix} 0 \\  \frac{1}{L_a} \end{bmatrix} v_m$
-->

<img src="img/SS3.png" alt="drawing" width="400"/>

## Aspectos prácticos

En este punto, tenemos un modelo de un motor DC, pero debemos aprender una estrategia para obtener los parámetros (los valores) a partir de un motor en particular dado. Por ejemplo, vamos a usar el siguiente motor de ejemplo: [Pololu Metal Gearmotors - 70:1 Metal Gearmotor 37Dx70L mm 12V with 64 CPR Encoder](https://www.pololu.com/product/4754)

![](img/motor_robot.jpg)

Para obtener unos primeros valores iniciales, hay una serie de fórmulas que nos facilitan la obtención de algunos parametros clave. En la referencia [3] nos explica como obtener estos parametros clave a partir de datos del Datasheet del motor como son las tablas y las curvas, todo para el mismo voltage aplicado, en este caso en particular son 12V.

**Estos datos se pueden extraer fácilmente de las siguientes figuras.**

![](img/curvas_motor_pololu.png)
![](img/tabla_motor_pololu.png)

|                     | TORQUE (Nm) | VELOCIDAD (rad/s) | INTENSIDAD (A) |
|:-------------------:|:-----------:|:-----------------:|:--------------:|
| SIN CARGA (NO-LOAD) |      0      |        15.7       |      0.11      |
|    CORTE (STALL)    |     2.65    |         0         |       5.2      |
|   MAX. EFICIENCIA   |     0.31    |        13.6       |      0.68      |
|    MAX. POTENCIA    |     1.37    |        7.65       |       2.6      |

Una vez hemos planteado la anterior tabla, aplicamos las siguientes fórmulas que podemos extraer de la referencia [3].

<img src="img/SS3.png" alt="drawing" width="400"/>

**Calcular la resistencia interna**

<img src="https://render.githubusercontent.com/render/math?math=R_m = \frac{V}{I_{(stall)}} = \frac{12 V}{5.2 A} = 2.3 \Omega">

**Calcular la constante de torque**

<img src="https://render.githubusercontent.com/render/math?math=K_T = \frac{T_{(Stall)}}{I_{(stall)} - I_{(No Load)}} = \frac{2.65 Nm}{5.2 A - 0.11 A} = 0.52 \frac{Nm}{A}">

**Calcular la contraelectromotriz**

S = speed = velocidad angular 

<img src="https://render.githubusercontent.com/render/math?math=K_e = \frac{V - I*R}{S} = \frac{12 - 2.3*0.11}{15.7} = 0.748 \frac{V}{rad/s}">

<img src="https://render.githubusercontent.com/render/math?math=K_e = \frac{V - I*R}{S} = \frac{12 - 2.3*0.68}{13.6} = 0.767 \frac{V}{rad/s}">

<img src="https://render.githubusercontent.com/render/math?math=K_e = \frac{V - I*R}{S} = \frac{12 - 2.3*1.37}{7.65} = 0.787 \frac{V}{rad/s}">

Promediamos los valores y obtenemos:

<img src="https://render.githubusercontent.com/render/math?math=K_e = \frac{V - I*R}{S} = \frac{0.748 + 0.767 + 0.787}{3} = 0.767 \frac{V}{rad/s}">

**Para calcular el resto de parametros se puede realizar de varias formas, una de ellas es estimar los valores mediante datos de entrada salida y el modelo [2]. Que son:**

**Momento de inertia, Inductancia eléctrica y constante de fricción viscosa del motor** y utilizamos algunos valores iniciales como base. 

**Momento de inercia [Kg m^2]** 

<img src="https://render.githubusercontent.com/render/math?math=J = 0.00001">  

**Constante de fricción viscosa [N m s]** 

<img src="https://render.githubusercontent.com/render/math?math=b = 0.1">  

**Inductancia eléctrica [H]** 

<img src="https://render.githubusercontent.com/render/math?math=L = 0.1">

Los pasos que hemos seguido para el ajuste de parametros son, ver primero la respuesta del sistema ante escalones, tanto con valores positivos, con valores negativos. 

Hemos ejecutado unos parametros base, como son los anteriormente descritos, estos nos dan una referencia a seguir. Pasos:
1. Ajustar la constante <img src="https://render.githubusercontent.com/render/math?math=K_e"> hasta que la ganancia tome el mismo valor la salida en regimen estacionario.
2. Ejecutar el algoritmo de estimación con el simulink proporcionado junto con la aplicación de Parameter Estimation, y así ajustar finamente los parametros del momento de inercia, la constante de fricción viscosa y la inductancia eléctrica.

Estos son los resultados obtenidos:

![](img/ident_model.png)

Como vemos son unos resultados con un modelo bastante parecido y con resultados satisfactorios. También se podría utilizar para estimar el torque.

Y los parametros son:

**Resistencia interna [Ohm]** 

<img src="https://render.githubusercontent.com/render/math?math=R = 2.3">  

**Constante de torque [(N*m)/A]** 

<img src="https://render.githubusercontent.com/render/math?math=K_T = 0.52">  

**Constante electromotriz [V/(rad/s)]** 

<img src="https://render.githubusercontent.com/render/math?math=K_e = 0.2557">

**Momento de inercia [Kg*m^2]** 

<img src="https://render.githubusercontent.com/render/math?math=J = 0044665">  

**Constante de fricción viscosa [N\*m*s]** 

<img src="https://render.githubusercontent.com/render/math?math=b = 0.108">  

**Inductancia eléctrica [H]** 

<img src="https://render.githubusercontent.com/render/math?math=L = 0.101">

### Como traducir la salida del microcontrolador en PWM a voltage [V]

Este aspecto es sencillo, aunque no se suele explicar, se da por asumido, simplemente es una relación de proporcionalidad entre el valor del PWM y el valor de voltage de referencia del sistema, por ejemplo, el voltage del sistema que he empleado es 12V. Y por otra parte, la resolución del PWM de este experimento, del MCU, es de 12 bits, es decir, un rango de valores de [0-4095], es decir, si tomamos como valor del PWM a 4095, la salida al motor que toma el driver es de 12V.

<img src="https://render.githubusercontent.com/render/math?math=K_v = 12/4096 = 0.002929">

Si tenemos una bateria y queremos que el sistema funcione según el modelo dado, podemos estar midiendo el voltage de la bateria a una baja frecuencia o con un filtro con una frecuencia de corte baja para poder tener un valor de la referencia en tiempo real y así hacer la conversión en tiempo real. 

Para mis proyectos recientes, he empleado este sensor que calidad precio proporciona gran rendimiento y es sencillo de calibrar y usar, y puedes obtener valores de voltage y amperaje en tiempo real.

[DF Robot - SEN0291 - Gravity: I2C Digital Wattmeter](https://wiki.dfrobot.com/Gravity:%20I2C%20Digital%20Wattmeter%20SKU:%20SEN0291)

<img src="img/sensor.jpg" alt="drawing" width="200"/>

### Referencias: (Versiones en PDF recortadas como copia de seguridad y sus bibliografías)
1. [Control Tutorials for MATLAB and Simulink (CTMS) - DC Motor Speed: System Modeling](https://ctms.engin.umich.edu/CTMS/index.php?example=MotorSpeed&section=SystemModeling) 
2. [Youtube - MATLAB Channel - Estimating Parameters of a DC Motor](https://www.youtube.com/watch?v=AfJnNFiUbfY)
3. [Modular Circuits - How to Read Motor Datasheets](https://www.modularcircuits.com/blog/articles/bridge-to-the-far-side/how-to-read-motor-datasheets/)
4. [Modular Circuits - Motor Modeling](https://www.modularcircuits.com/blog/articles/bridge-to-the-far-side/motor-modeling/)
5. [Control Automático Educación - Modelo de Motor DC](https://controlautomaticoeducacion.com/analisis-de-sistemas/modelo-de-motor-dc/)
6. [Modelo Matemático MOTOR DC ⭐️ Explicación y SIMULINK [Parte 1]](https://www.youtube.com/watch?v=d1xfirFBd4Q) - [Modelo Matemático MOTOR DC ⭐️ Parámetros Experimentales [Parte 2] - DFRobot](https://www.youtube.com/watch?v=av7eS0-lWtU)
- [Pololu Metal Gearmotors - 70:1 Metal Gearmotor 37Dx70L mm 12V with 64 CPR Encoder](https://www.pololu.com/product/4754) - [Datasheet](https://www.pololu.com/file/0J1736/pololu-37d-metal-gearmotors-rev-1-2.pdf)

### [Cómo mostrar fórmulas matemáticas al estilo de LaTeX en Github en archivos Markdown](https://gist.github.com/a-rodin/fef3f543412d6e1ec5b6cf55bf197d7b)

Ejemplo: <img src="https://render.githubusercontent.com/render/math?math=e^{i \ p i} = -1">

Se escribiría de la siguiente forma: sin las comillas para mostrar la caja con el código.
```
<img src="https://render.githubusercontent.com/render/math?math=e^{i \ p i} = -1">
```