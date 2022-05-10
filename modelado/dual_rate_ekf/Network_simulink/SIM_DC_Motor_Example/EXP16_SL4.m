%% Crear un bus para emplearlo como paquete
NTS = 10;  % Multiplos del periodo de muestreo
NMA = NTS; % Multiplicidad de acciones de control
hA = 5;  % Numero pasos adelante ACTUADOR
% TENER EN CUENTA QUE SON hA-1 pasos adelante, 
% por razones de programación se debe suponer un paso
% hA = 1 para hacer una simulación del propio instante

Ns = 1; % Numero de sensores
Nx = 2; % Numero de estados
Ny = 1; % Numero de salidas
Nu = 1; % Numero de entradas

% https://www.youtube.com/watch?v=t23IBdTxZyI
% Simulink Util - Packet SC - Bus Creator
% One time created - stored on SLU_PETC.sldd - Simulink Data Dictionary
Simulink.Bus.createObject('SU_Packet_SC_Bus_Creator','SU_Packet_SC_Bus_Creator/bus_packet_SC');
Simulink.Bus.createObject('SU_Packet_CA_Bus_Creator','SU_Packet_CA_Bus_Creator/bus_packet_CA');

% %%
% % CHANNELS
% SENSOR TO CONTROLLER
SC_DP_P = 0.4;
SC_DP_S = 4050;
% SC_VD_ETA = 0;
% SC_VD_PHI = 0;
% SC_VD_S = 5000;
% CONTROLLER TO ACTUATOR
CA_DP_P = 0.4;
CA_DP_S = 6000;
% CA_VD_ETA = 0;
% CA_VD_PHI = 0;
% CA_VD_S = 5000;

% CONTROLLER
VS_CTRL = 1; % PE CTRL V1
% VS_CTRL = 2; % EV CRTL V1

% NOISE
U_VAR = 0.0005; % ACTUATOR VARIANCE
U_S   = 3000;   % ACTUATOR SEED
S_VAR = 0.0005; % SENSOR VARIANCE
S_S   = 9000;   % SENSOR SEED