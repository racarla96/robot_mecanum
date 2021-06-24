# Identify the motor
I have used the chasis of the robot model "4WD mecanum wheel mobile arduino robotics car" from Nexusrobot.com . 

I changed all the electronic using these devices:
- Arduino Due
- Polulu Motors 37Dx70L with encoder 64 CPR and reductor 70:1
- Adafruit MotorShield v2 - [Library Modified to accept from [0 - 255] to [0 - 4095]](https://github.com/adafruit/Adafruit_Motor_Shield_V2_Library)

Our purpose is identify the motor in velocity with the wheel attach to the motor:

![](img/tf_motor_generic.png)

the input output response plot:

![](data/io_response/io_response.png)

