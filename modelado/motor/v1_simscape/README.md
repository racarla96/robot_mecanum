# Identify the motor
I have used the chasis of the robot model "4WD mecanum wheel mobile arduino robotics car" from Nexusrobot.com . 

I changed all the electronic using these devices:
- [Arduino Due](https://store.arduino.cc/arduino-due)
- [Polulu Motors 37Dx70L with encoder 64 CPR and reductor 70:1](https://www.pololu.com/product/2825)
- [Adafruit MotorShield v2](https://learn.adafruit.com/adafruit-motor-shield-v2-for-arduino) - [Library Modified to accept from [0 - 255] to [0 - 4095]](https://github.com/adafruit/Adafruit_Motor_Shield_V2_Library)

Reading the [Encoder Library - PaulStoffregen](https://github.com/PaulStoffregen/Encoder) and see Arduino code implementation.

Motor + Wheel:

![](img/Polulu37Dx70L.jpg)

![](img/mecanum-wheel.jpg)

## Our purpose is identify the motor in velocity with/out the wheel attach to the motor:

![](img/tf_motor_generic.png)

where:

![](img/TU2V.png)

- ![](img/U.png) are the input of the PWM driver between 0 to 4096 >> ![](img/R2.png) where n are the number of bits of the resolution of the driver, for example, Adafruit use a 12 bits resolution PWM.

![](img/TVR.png)

- ![](img/Vp.png) are the total voltage getting from battery or constant power supply. For a constant power supply ![](img/Vp.png) are constant. To identify the tranfer function is recommended identify the system with constant voltage.

In this case, the **Vp** are **constant** with the value of **12V/4096 = 0.0029**.

#### **Without wheel**

the input output response plot :

![](img/io_response_no_wheel.png)

the step response plot **6V**:

![](img/step_response_no_wheel_middle.png)

the step response plot **12V**:

![](img/step_response_no_wheel_full.png)

#### **With wheel**

the input output response plot :

![](img/io_response_wheel.png)

the step response plot **6V**:

![](img/step_response_wheel_middle.png)

the step response plot **12V**:

![](img/step_response_wheel_full.png)

#### **Transfer Function Identified With Wheel**

![](img/tf_identified.png)

##### **Simscape**

![](img/Simscape/SimscapeData.PNG)

![](img/Simscape/SimscapeModel.PNG)

-------------------------------------------

When identifying a motor we must take into account whether this motor uses a battery as a power source because the battery does not supply a constant voltage to the driver that controls the motor. It must be taken into account that the voltage provided by the driver is proportional to the current voltage of the battery and the reference value of the PWM. The PWM reference value can be controlled by us, but the battery voltage cannot, therefore if the battery voltage drops, the voltage applied to the motor will also.

Let's take an example, suppose that the driver has an I2C communication interface which has a 12-bit register [0-4096] to emit a pwm proportional to the value in the register and also proportional to the voltage level of the battery. In this imaginary experiment, we are going to introduce a value of 50% of the register, this will give us a signal of 50% proportional to the current voltage level.

If throughout the use of the system, the battery voltage drops, the action applied to the motor in voltage will be lower, therefore, in this situation a controller with a model identified according to the voltage will be a correct model, as long as When the voltage reference is correctly transformed between the voltage to be applied and the pwm applied to the motor, for this we must have a proportional constant that evolves with time and that transforms the voltage reference into a pwm reference.

A trick to mitigate this phenomenon and not affect the behavior of the system is to identify the point of battery voltage drop, at which the battery begins to have a very steep slope of voltage drop. Looking at the following graph, we can place the point at 1.1-1.2V, throughout its range, make the input-output graph and limit the control reference to the speed that it can provide us when the battery is at the minimum point. 

Google translate

**NiMh Discharge Graph**
![](img/NiMh-discharge-graph.jpg)

-------------------------------------------

A la hora de identificar un motor debemos de tener en cuenta si este motor utiliza una batería como fuente de alimentación porque la batería no suministra un voltaje constante al driver que controla el motor. Hay que tener en cuenta qué el voltaje proporcionado por el driver es proporcional al voltaje actual de la batería y el valor de referencia del PWM. El valor de referencia de PWM podemos controlarlo nosotros, pero el voltaje de la bateria no, por tanto si el voltaje de la batería cae, el voltaje aplicado al motor también.

Pongamos un ejemplo, suponemos que el driver tiene una interfaz de comunicación I2C el cual tiene un registro de 12 bits [0-4096] para emitir un pwm proporcional al valor en el registro y también proporcional al nivel de voltaje de la bateria. En este experimento imaginario, vamos a introducir un valor del 50% del registro, esto nos dará una señal del 50% proporcional al nivel de voltaje actual.

Si a lo largo de la del uso del sistema, el voltaje de la batería cae, la acción aplicada al motor en voltaje será menor, por tanto, en esta situación un controlador con un modelo identificado según el voltaje será un modelo correcto, siempre y cuando la referencia de voltaje sea transformada correctamente entre voltaje que se quiere aplicar y el pwm aplicado al motor, para ello debemos tener un constante proporcional que evoluciona con el tiempo y que transforma la referencia de voltaje en referencia de pwm. 

Un truco para miticar este fenómeno y que no afecte al comportamiento del sistema es identificar el punto de caída de voltaje de la batería, en el cual la batería empieza a tener una pendiente muy pronunciada de caída de voltaje. Mirando la siguiente gráfica, podemos situar el punto en 1.1-1.2V, en todo su rango, realizar la gráfica de entrada-salida y limitar la referencia del control a la velocidad que nos puede proporcionar cuando la batería esta en el punto minimo.

