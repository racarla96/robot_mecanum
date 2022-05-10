close all;
clear all;
clc;

% Simulation Period parameters
% Default Period
SIM_Base_Period_T = 0.0001; % Fixed-step Runge-Kutta (ode4) Period (s)
SIM_Base_SM_Period_T = SIM_Base_Period_T; % Simscape Period
% 0.0001 s = 0.1 ms = 100 us

% Initialize default simulation parameters
s_sim_a_init_params

% Simulation trajectories
Traj_id = -1;
s_sim_a_trajectories

% Simulation Control Parameters
SIM_CTRL_Period_T = 0.1;

% Network Sampling time
SIM_NETWORK_PERIOD_CA = 0.1;
SIM_NETWORK_SEED_CA = 20000;
SIM_NETWORK_PROB_CA = 0;

SIM_NETWORK_PERIOD_SC = 0.1;
SIM_NETWORK_SEED_SC = 30000;
SIM_NETWORK_PROB_SC = 0;

% gaussian(0,var_w_pred_w1,seed_pred_w1)
% gaussian(0,var_w_pred_w2,seed_pred_w2)
% gaussian(0,var_w_pred_w3,seed_pred_w3)
% gaussian(0,var_w_pred_w4,seed_pred_w4)
% gaussian(0,var_w_pred_vx,seed_pred_vx)
% gaussian(0,var_w_pred_vy,seed_pred_vy)
% gaussian(0,var_w_pred_wo,seed_pred_wo)
% gaussian(0,var_w_pred_x,seed_pred_x)
% gaussian(0,var_w_pred_y,seed_pred_y)
% gaussian(0,var_w_pred_o,seed_pred_o)

%%% Simulations structure %%%
id = 1;

simulation(id).name        = "Mono 0.1s - No Estimator";    % Name of the experiment.
simulation(id).plot_name   = "SR 0.1s  - MPP";              % Legend Name for plots
simulation(id).slx_name    = "a2_Nexus_Mono";               % File name of the simulink experiment
simulation(id).folder_name = "e0_Mono_0";                   % Folder name experiment
simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 0;     % See environment running
simulation(id).storeData   = 0;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = SIM_CTRL_Period_T; % Period - seg
simulation(id).N           = 1;                 % Period - multiplos de T
simulation(id).PERIOD_CA   = 1;                 % Period - multiplos de T
simulation(id).PERIOD_SC   = 1;                 % Period - multiplos de T
simulation(id).PROB_CA     = 0;
simulation(id).PROB_SC     = 0;
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).J4          = 0;
simulation(id).J5          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;
