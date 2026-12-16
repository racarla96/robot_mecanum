%% EXPERIMENTO 2
% DROPS - SENSOR TO CONTROLLER
% COMPONSATE DROPS

% CHANNELS
% SENSOR TO CONTROLLER
SC_DP_P = 0.4;
SC_DP_S = 4000;
% CONTROLLER TO ACTUATOR
% SC_CA_P = 0.1;
% SC_CA_S = 6000;

% CONTROLLER
VS_CTRL = 1; % PE CTRL V1
% VS_CTRL = 2; % EV CRTL V1

%% Crear un bus para emplearlo como paquete
% NTS = 1;  % Multiplos del periodo de muestreo
% NMS = 1;  % Multiplicidad de mediciones
% NuS = 1;  % Numero de SENSORES
% hS = 1;   % Numero pasos adelante SENSORS

NTA = 1; % Multiplos del periodo de muestreo
NMA = 1; % Multiplicidad de acciones de control
NuA = 1; % Numero de ACTUADORES
hA = 10;  % Numero pasos adelante ACTUADOR

% https://www.youtube.com/watch?v=t23IBdTxZyI
% Simulink Util - Packet SC - Bus Creator
% One time created - stored on SLU_PETC.sldd - Simulink Data Dictionary
%Simulink.Bus.createObject('SU_Packet_SC_Bus_Creator','SU_Packet_SC_Bus_Creator/bus_packet_SC');
Simulink.Bus.createObject('SU_Packet_CA_Bus_Creator','SU_Packet_CA_Bus_Creator/bus_packet_CA');