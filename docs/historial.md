# Historial: origen de cada carpeta

Cada repositorio original se importó con `git filter-repo --to-subdirectory-filter` y se fusionó con
`--allow-unrelated-histories`, así que `git log -- <carpeta>` muestra sus commits originales.
Se dejaron fuera del árbol actual las cachés de Simulink (`slprj/`, `*.slxc`), que siguen en el historial.

| Carpeta | Repositorio original | Periodo |
| --- | --- | --- |
| firmware/due_microros | racarla96/ros2_mecanum_robot | 2025 |
| firmware/legacy_simulink_rosserial | racarla96/Simulink_Arduino_Mecanum_Robot_with_rosserial_ROS_1_Noetic | 2024 |
| hardware/cad/nexus_4wd | racarla96/Nexus_Robot_Mecanum_4WD | 2023 |
| hardware/cad/base | racarla96/Robot_Mecanum_Wheel_Base | 2024 |
| modelado/motor/teoria | racarla96/Ident_Ident_Model_State_Space_Pololu_Motor_70 | 2021–2023 |
| modelado/motor/identificacion | racarla96/Identification_DC_Motor_State_Space_with_Matlab | 2023 |
| modelado/motor/v1_simscape | racarla96/Ident_Model_Simscape_Pololu_Motor_70_OLD | 2021 |
| modelado/robot_simscape | racarla96/Simscape_Robot_Mecanum | 2024 |
| modelado/dual_rate_ekf | racarla96/MECANUM_WHEEL_MOBILE_3nd_iteration | 2022 |

Las mallas `.dae` de `hardware/cad/nexus_4wd` pesan entre 50 y 98 MB cada una; están por debajo del
límite de 100 MB de GitHub, pero si crecen habrá que pasarlas a Git LFS o simplificarlas.
