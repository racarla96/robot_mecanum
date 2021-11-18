# Identificación de los parámetros de un motor DC para un modelo matemático en espacio de estados.

El próposito de esta entrada es la obtención del módelo matemático y los párametros que conforman un motor de corriente continua (DC)*. Una parte de estos parámetros mediante datos empíricos, sirviendo también como la validación del módelo. Este módelo puede ser más o menos complejo, ya sea con reductora o sin reductora, con carga y sin carga adicional en el eje rígido. Recordad que un módelo es una aproximación ya sea para diseñar un controlador o un observador del estado.

**(\*) Las abreviaturas están en inglés.**

## Módelo físico

Mecanica y Circuito eléctrico equivalente

![1](img/1_esquema_mecanico_electrico_motor_dc.png)
**[1] Módelo físico - Mecánico y Eléctrico**

Los parametros físicos a hallar son:


### Referencias: (Versiones en PDF recortadas como copia de seguridad y sus bibliografías)
1. [Control Tutorials for MATLAB and Simulink (CTMS) - DC Motor Speed: System Modeling](https://ctms.engin.umich.edu/CTMS/index.php?example=MotorSpeed&section=SystemModeling) 
2. [Youtube - MATLAB Channel - Estimating Parameters of a DC Motor](https://www.youtube.com/watch?v=AfJnNFiUbfY)
3. [Modular Circuits - How to Read Motor Datasheets](https://www.modularcircuits.com/blog/articles/bridge-to-the-far-side/how-to-read-motor-datasheets/)
4. [Modular Circuits - Motor Modeling](https://www.modularcircuits.com/blog/articles/bridge-to-the-far-side/motor-modeling/)
5. [Control Automático Educación - Modelo de Motor DC](https://controlautomaticoeducacion.com/analisis-de-sistemas/modelo-de-motor-dc/)
- [Datasheet - vnh3asp30-e](https://www.st.com/resource/en/datasheet/vnh3asp30.pdf)
- [Pololu Metal Gearmotors - Datasheet - 70:1 Metal Gearmotor 37Dx70L mm 12V with 64 CPR Encoder](https://www.pololu.com/product/4754)

### [Cómo mostrar fórmulas matemáticas al estilo de LaTeX en Github en archivos Markdown](https://gist.github.com/a-rodin/fef3f543412d6e1ec5b6cf55bf197d7b)

Ejemplo: <img src = "https://render.githubusercontent.com/render/math?math=e^{i \ p i} = -1">

Se escribiría de la siguiente forma: sin las comillas para mostrar la caja con el código.
```
<img src = "https://render.githubusercontent.com/render/math?math=e^{i \ p i} = -1">
```