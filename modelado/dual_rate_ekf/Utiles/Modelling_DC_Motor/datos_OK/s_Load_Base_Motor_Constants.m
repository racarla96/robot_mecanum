% R = 10;         % Armature resistance = R [Ohm]
% L = 2.75E-2;   % Armature inductance = L [H]
% K = 1.3953;    % Back emf constant   = K [V/(rad/s)]
% J = 5E-3; % Rotor inertia       = J [kg*m^2]
% b = 3.5077E-3; % Rotor damping       = b [N*m/(rad/s)]

R = 7.5477;   % Armature resistance = R [Ohm]
L = 0.14481;  % Armature inductance = L [H]
K = 1.2512;   % Back emf constant   = K [V/(rad/s)]
J = 0.017286; % Rotor inertia       = J [kg*m^2]
b = 0.031472; % Rotor damping       = b [N*m/(rad/s)]

% Attach a wheel on end shaft
JL = 0.017286 + 0.0005; % Rotor inertia       = J [kg*m^2]


A = [0 1 0
    0 -b/J K/J
    0 -K/L -R/L];
B = [0 ; 0 ; 1/L];
C = [1 0 0; 0 1 0; 0 0 1];
D = [0; 0; 0];

motor_ss = ss(A,B,C,D)