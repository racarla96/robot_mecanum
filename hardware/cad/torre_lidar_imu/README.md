# Torre para RPLIDAR C1 e IMU SLAMTEC

Pieza impresa que apoya en las aletas de la IMU, comparte sus cuatro tornillos y lleva el C1 encima. El cable del
lidar sale por el lado del conector de la IMU y se sujeta con una brida.

![Torre con la IMU y el lidar](vista.png)

- `torre.3mf` y `torre_para_imprimir.stl`: ya colocados boca abajo, sin soportes. PETG, 4 perímetros, 30 %, unos 37 g.
- Tornillos: 4 M2.5x6 desde abajo para el C1 (máximo 4 mm dentro del lidar) y 4 M4 para la IMU; torre y aleta ocupan
  6,5 mm de su largo.
- Montaje: primero el lidar en la torre, luego la torre sobre la IMU.

| Altura sobre la base de la IMU | mm |
| --- | --- |
| Cara superior de la aleta (medida sobre la foto, por confirmar) | 1,5 |
| Base del lidar | 40,0 |
| Plano del láser | 69,8 |

Las mallas de `ros2/robot_mecanum_description/meshes` son de este modelo, en mm. Si cambia la altura de la torre, hay que
regenerarlas y cambiar las medidas en `urdf/torre_lidar_imu.xacro` y en `mvsim/robot_mecanum.vehicle.xml`.
