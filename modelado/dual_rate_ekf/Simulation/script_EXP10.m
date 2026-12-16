%% Crear un bus para emplearlo como paquete
TG = 0.001; % Simulation Time 
T = 0.1;
NTS = 1;  % Multiplos del periodo de muestreo
NMA = 20; % Multiplicidad de acciones de control
hA = 1;  % Numero pasos adelante ACTUADOR

Ns = 9; % Numero de sensores
Nu = 7; % Numero de entradas
Nue = 4; % Numero de entradas EKF

Nx = 10; % Numero de estados del sistemas

% https://www.youtube.com/watch?v=t23IBdTxZyI
% Simulink Util - Packet SC - Bus Creator
% One time created - stored on SLU_PETC.sldd - Simulink Data Dictionary
Simulink.Bus.createObject('SU_Packet_SC_Bus_Creator','SU_Packet_SC_Bus_Creator/bus_packet_SC');
Simulink.Bus.createObject('SU_Packet_CA_Bus_Creator','SU_Packet_CA_Bus_Creator/bus_packet_CA');

% %%
% % CHANNELS
% SENSOR TO CONTROLLER
SC_DP_P = 0;
SC_DP_S = 4050;
SC_VD_ETA = 0.05;
SC_VD_PHI = 0.08;
SC_VD_S = 4000;
% CONTROLLER5 TO ACTUATOR
CA_DP_P = 0;
CA_DP_S = 6000;
CA_VD_ETA = 0.05;
CA_VD_PHI = 0.08;
CA_VD_S = 6000;

% CONTROLLER
VS_CTRL = 1; % PE CTRL V1
% VS_CTRL = 2; % EV CRTL V1

% NOISE
U_VAR = 0.0005; % ACTUATOR VARIANCE
U_S   = 3000;   % ACTUATOR SEED
S_VAR = 0.0005; % SENSOR VARIANCE
S_S   = 9000;   % SENSOR SEED

% EVENTS SC
SC_PHI = 0.5;