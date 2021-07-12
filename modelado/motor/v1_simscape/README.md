# Identify the motor
I have used the chasis of the robot model "4WD mecanum wheel mobile arduino robotics car" from Nexusrobot.com . 

I changed all the electronic using these devices:
- [Arduino Due](https://store.arduino.cc/arduino-due)
- [Polulu Motors 37Dx70L with encoder 64 CPR and reductor 70:1](https://www.pololu.com/product/2825)
- [Adafruit MotorShield v2](https://learn.adafruit.com/adafruit-motor-shield-v2-for-arduino) - [Library Modified to accept from [0 - 255] to [0 - 4095]](https://github.com/adafruit/Adafruit_Motor_Shield_V2_Library)

Our purpose is identify the motor in velocity with/out the wheel attach to the motor:

![](img/tf_motor_generic.png)

the input output response plot with wheel:

![](data/io_response/io_response.png)


the input output response plot with wheel:

![](data/io_response_wheel/io_response_wheel.png)

Motor + Wheel:

![](img/Polulu37Dx70L.jpg)

![](img/mecanum-wheel.jpg)


A la hora de identificar un motor debemos de tener en cuenta si este motor utiliza una batería como fuente de alimentación porque posiblemente la batería no suministre un voltaje constante al driver que controla el motor. Hay que tener en cuenta qué el voltaje proporcionado por el driver es proporcional al voltaje actual de la batería por tanto si el voltaje de la batería cae, el voltaje aplicado también,

Pongamos un ejemplo, suponemos que el driver tiene una interfaz de comunicación I2C el cual tiene un registro de 12 bits [0-4096] para emitir un pwm proporcional al valor en el registro y también proporcional al nivel de voltaje. En este experimento imaginario, vamos a introducir un valor del 50% del registro, esto nos dará una señal del 50% proporcional al nivel de voltaje actual.

Si a lo largo de la del uso del sistema, el voltaje de la batería cae la acción aplicada al motor en voltaje será menor, por tanto, en esta situación un controlador con un modelo identificado en todo el rango de la batería, por ejemplo, de 10V a 14V, va ir aumentando la acción hasta saturar la acción de control y no poder alcanzar ya el objetivo cuando la batería ya no pueda suministrar la suficiente corriente.

Un truco para evitar este fenómeno es identificar el punto de caída de voltaje de la batería, en el cual la batería empieza a tener una pendiente muy pronunciada de caída de voltaje. Mirando la siguiente gráfica, podemos situar el punto en 1.1-1.2V, en todo su rango, realizar la gráfica de entrada-salida y limitar la referencia del control a la velocidad que nos puede proporcionar cuando la batería esta llena. Si el controlador está correctamente hecho, por ejemplo, queremos controlar la velocidad, y la batería cae hasta este punto, el sistema empezará a aplicar mayor acción de control.

