% Change parameters
% DRV_Motor_TBR = 0.1; % Total bridge on resistance
% DRV_Motor_FDR = 0.2; % Freewheeling diode on resistance
% DC_Motor_H = 0.1; % Armature inductance
% DC_Motor_J = 0.2; % Rotor inertia
% DC_Joint_J = 0.2; % Joint inertia

% Parameter to adjust when
% add some weight to the motor
DC_Joint_J = 0.27546
DC_Motor_H = 0.043056
DC_Motor_J = 0.21316
DC_Motor_NLS = 217.36
DC_Motor_TG = 1.2081

% From Datasheet
DC_Motor_ST = 0.0494309; % Stall Torque
DC_Motor_NLC = 0.11; % No-load current

% From Data
Deadzone_U = 178;
DRV_Motor_ETH = (Deadzone_U/4096) * 5; % Enable Threshold Voltage

% Not important parameters
DRV_Motor_RTH = 0.001; % Reverse Threshold Voltage
DRV_Motor_BTH = 0.001; % Braking Threshold Voltage

