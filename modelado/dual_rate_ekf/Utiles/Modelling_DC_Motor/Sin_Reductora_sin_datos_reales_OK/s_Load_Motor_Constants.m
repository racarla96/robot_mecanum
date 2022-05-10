R = 4;         % Armature resistance = R [Ohm]
L = 2.75E-6;   % Armature inductance = L [H]
K = 0.0274;    % Back emf constant   = K [V/(rad/s)]
J = 3.2284E-6; % Rotor inertia       = J [kg*m^2]
b = 3.5077E-6; % Rotor damping       = b [N*m/(rad/s)]

A = [0 1 0
    0 -b/J K/J
    0 -K/L -R/L];
B = [0 ; 0 ; 1/L];
C = [1 0 0; 0 1 0; 0 0 1];
D = [0; 0; 0];

motor_ss = ss(A,B,C,D)