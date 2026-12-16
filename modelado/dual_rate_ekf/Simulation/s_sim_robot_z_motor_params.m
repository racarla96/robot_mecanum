% Motor Parameters
MOTOR_Period_T = 0.01; % 0.01 s = 10 ms
MOTOR_WHEEL_LPF = tf([0.04762 0.04762], [1 -0.9048], MOTOR_Period_T);

% Parameter to adjust when
% add some weight to the motor
DC_Motor_TG  = 0.95; % Torque Gain

% From Datasheet
DC_Motor_ST = 0.0494309; % Stall Torque
DC_Motor_NLS = 10000; % No Load Speed
DC_Motor_NLC = 0.11; % No-load current

% From Data - Experimentally
%DRV_Deadzone_U = 178;
DRV_Deadzone_U = 128;
DRV_Motor_ETH = (DRV_Deadzone_U/4096) * 5; % Enable Threshold Voltage

% Not important parameters
DRV_Motor_RTH = 0.001; % Reverse Threshold Voltage
DRV_Motor_BTH = 0.001; % Braking Threshold Voltage

% Adjusted by Sensitivity Analysis based on default parameters
DRV_Motor_TBR = 0.103713742739580; % Total bridge on resistance
DRV_Motor_FDR = 0.195188957589077; % Freewheeling diode on resistance
DC_Motor_H = 0.192915716702154; % Armature inductance
DC_Motor_J = 0.213163229499973; % Rotor inertia
DC_Joint_J = 0.192319441127320; % Joint inertia

% Nominal Voltage in Motor DC -> 12V
DC_Motor_V = 12;

% Controller Discrete
DC_Motor_P = 0.825/4; % Kp
DC_Motor_I = 1; % Ki
DC_Motor_D = 0.4; % Ki

DC_Motor_Upper_Sat_Ref = 18;
DC_Motor_Lower_Sat_Ref = -18;

