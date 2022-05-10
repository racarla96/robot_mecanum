%% Motor Model

J = 0.01; % (J) - moment of inertia of the rotor [kg.m^2]
b = 0.1;  % (b) - motor viscous friction constant [N.m.s]
K = 0.01; % (K) - Ke - electromotive force constant [V/rad/s] = Kt - motor torque constant [N.m/A]
R = 1;    % (R) - electric resistance - [Ohm]
L = 0.5;  % (L) - electric inductance - [H]

A=[-b/J K/J
   -K/L -R/L];
B=[0; 1/L];
C=[1 0];
D=[0];

PLANT_C = ss(A, B, C, D);
PLANT_D = c2d(PLANT_C, T, 'zoh');

% % FIRST ORDER APROXIMATION
% s = tf('s');
% tau = 0.57;
% G = K*10/(tau*s+1);
% 
% % Compare plants
% figure;
% step(PLANT_C);
% hold on;
% step(PLANT_D);
% step(G);
% legend('Continous','Discrete','FO-C');