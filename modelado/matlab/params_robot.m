function P = params_robot()
%PARAMS_ROBOT  Parámetros reales del robot mecanum (Nexus 4WD + Pololu 37D 70:1).
%
%   P = params_robot() devuelve una estructura con todos los parámetros que
%   usan los scripts p00..p08. Es el ÚNICO sitio donde se cambian números.
%
%   Convención (la misma que docs/modelo_y_estimacion.md y que
%   mecanum_drive_controller de ros2_controllers):
%     - Ruedas en orden FL, FR, RL, RR (delantera izq., delantera dcha., ...)
%     - Velocidad del cuerpo  nu = [vx; vy; wz]  (x adelante, y izquierda)
%     - Velocidades de rueda  w  = (1/r) * J * nu,  con
%           J = [1 -1 -(lx+ly);
%                1  1  (lx+ly);
%                1  1 -(lx+ly);
%                1 -1  (lx+ly)]
%
%   Origen de cada valor: ver comentarios. Lo marcado con (A MEDIR) es una
%   estimación razonable que conviene sustituir por una medida.

%% Geometría
P.r  = 0.050;      % radio de rueda [m] (rueda mecanum de 100 mm)
P.lx = 0.150;      % semidistancia entre ejes delantero/trasero [m] (Rafa, dic. 2026; confirmar midiendo)
P.ly = 0.150;      % semi-vía izquierda/derecha [m] (Rafa, dic. 2026: Lx = Ly = 0,15; confirmar midiendo)
P.L  = P.lx + P.ly;

%% Masas e inercias del cuerpo (A MEDIR)
P.m  = 3.0 + 4*0.35; % masa total [kg] (A MEDIR; 3 kg chasis + 0,35 kg por rueda, como el URDF)
P.Iz = P.m*((2*P.lx+0.05)^2 + (2*P.ly+0.05)^2)/12;   % placa rectangular [kg m^2]

%% Motor Pololu 37D 70:1, 12 V, encoder 64 CPR  (referido al EJE DE SALIDA)
% R y Kt de la hoja de datos (12 V: 5,2 A y 2,65 N·m en bloqueo).
% Ke, J, Coulomb y L reidentificados con los ensayos en escalón de los 4
% motores (repo Identification_DC_Motor_State_Space_with_Matlab), teniendo
% en cuenta que el INA219 mide corriente de BATERÍA: i_bat = duty * i_motor.
% Nota: con la rueda girando en vacío no se puede separar Kt de J (solo su
% cociente), por eso Kt se fija con la hoja de datos.
P.mot.R   = 2.3;       % resistencia de armadura [Ohm]
P.mot.Lm  = 5e-3;      % inductancia [H] (mal identificable a 40 Hz; ~ms)
P.mot.Kt  = 0.51;      % constante de par en el eje de salida [N m/A] (incluye rendimiento reductora)
P.mot.Ke  = 0.69;      % constante contraelectromotriz en eje de salida [V s/rad]
P.mot.J   = 0.0082;    % inercia en el eje de salida (rotor*70^2 + reductora + rueda) [kg m^2]
P.mot.b   = 1e-4;      % fricción viscosa [N m s/rad] (identificada ~0)
P.mot.tc  = 0.11;      % fricción de Coulomb [N m]
% Dispersión entre los 4 motores identificados (para robustez / alcanzabilidad)
% (herramientas/reidentificar_motor.m; motores M1..M4 asignados a FL FR RL RR por suposición)
P.mot.Ke_i = [0.678 0.678 0.687 0.698];
P.mot.J_i  = [0.00803 0.00819 0.00816 0.00798];
P.mot.tc_i = [0.090 0.133 0.097 0.086];
P.mot.Imax = 1.2;      % corriente continua por canal del TB6612 (Motor Shield V2) [A]
P.mot.Ipk  = 3.0;      % pico por canal del TB6612 [A]

%% Contacto rueda-suelo (sólo para el modelo con deslizamiento)
% Valores del modelo Simscape (s_sim_robot_z_roller_contact_params.m).
P.cont.mu   = 0.3;              % coef. de rozamiento dinámico
P.cont.mus  = 0.5;              % estático (informativo)
P.cont.N    = P.m*9.81/4;       % carga normal por rueda [N] (reparto uniforme)
P.cont.eps  = 0.01;             % velocidad de deslizamiento de transición [m/s]

%% Alimentación y electrónica
P.Vbus   = 12.0;       % bus regulado por el buck-boost [V]
P.pwmBits = 12;        % Motor Shield V2: PWM de 12 bits (0..4095)
P.cpr    = 64*70;      % cuentas por vuelta de rueda (encoder 64 CPR x 70) = 4480
P.Ts     = 1/40;       % periodo del lazo de control del Arduino [s]

%% Límites derivados (ver p02_saturacion.m)
% Velocidad de rueda máxima en vacío con el bus a P.Vbus:
P.wmax = (P.Vbus - P.mot.R*P.mot.tc/P.mot.Kt)/P.mot.Ke;   % [rad/s]
end
