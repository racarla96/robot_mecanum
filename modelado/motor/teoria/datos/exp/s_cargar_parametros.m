clear all;
close all;

J = 0.01; % Moment of Inertia of the Rotor [Kg*m^2]
b = 0.1;  % Motor Viscous Friction Constant [N*m*s]
K = 0.1;  % Motor Torque Constant [N*m/A] and Electromotive Force Constant [V/(rad/s)]
R = 1;    % Electric Resistance [Ohm]
L = 0.5;  % Electric Inductance [H]

% You can get this value from initial information,
% What is the minimum voltage need it to start to moving the motor?
D_V = 0.5; % Deadzone Voltage -