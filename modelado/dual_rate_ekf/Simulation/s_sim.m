%% CLEAN ALL
clear all   % CLEAN WORKSPACE
close all   % CLOSE ALL FIGURES
clc         % CLEAR COMMAND WINDOW

% Simulation Period parameters
% Default Period - 0.0001 s = 0.1 ms = 100 us
SIM_Base_Period_T = 0.001; % Fixed-step Runge-Kutta (ode4) Period (s)

% Initialize default simulation parameters
s_sim_init_params
 
% Simulation trajectories
Traj_id = -1;
s_sim_a_trajectories

% Pure Pursuit Algorithm
PP_V = 0.2; % m/s 
PP_L = 0.5; % m

% Simulation Control Parameters
SIM_CTRL_Period_T = 0.1;
SIM_CTRL_Period_N = 1;

%%% Simulations structure %%%
id = 1;

%%%%%%%%%%%%%%%%
% NOMINAL CASE %
%%%%%%%%%%%%%%%%

simulation(id).name        = "EKF 0.1s";  % Name of the experiment.
simulation(id).plot_name   = "EKF 0.1s";  % Legend Name for plots
simulation(id).exp_name    = "EXP0";      % Name experiment for slx, script and folder results
simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 0;     % See environment running
simulation(id).storeData   = 0;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = SIM_CTRL_Period_T; % Period - seg
simulation(id).N           = SIM_CTRL_Period_N; % Period - multiplos de T
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% NO STEPS AHEAD AND NO DUALRATE %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% simulation(id).name        = "EKF 0.1s DP 0.1";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.1";  % Legend Name for plots
% simulation(id).exp_name    = "EXP1";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 1; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 1; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.3";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.3";  % Legend Name for plots
% simulation(id).exp_name    = "EXP3";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 1; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.4";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.4";  % Legend Name for plots
% simulation(id).exp_name    = "EXP4";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 1; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.5";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.5";  % Legend Name for plots
% simulation(id).exp_name    = "EXP5";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 1; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.6";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.6";  % Legend Name for plots
% simulation(id).exp_name    = "EXP6";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 1; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% 
% simulation(id).name        = "EKF 0.1s N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP0N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.1 N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.1 N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP1N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.2 N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.2 N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP2N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.3 N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.3 N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP3N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.4 N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.4 N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP4N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.5 N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.5 N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP5N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.6 N=2";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.6 N=2";  % Legend Name for plots
% simulation(id).exp_name    = "EXP6N2";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% 
% simulation(id).name        = "EKF 0.1s N=3";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s N=3";  % Legend Name for plots
% simulation(id).exp_name    = "EXP0N3";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 3; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.1 N=3";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.1 N=3";  % Legend Name for plots
% simulation(id).exp_name    = "EXP1N3";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 3; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.2 N=3";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.2 N=3";  % Legend Name for plots
% simulation(id).exp_name    = "EXP2N3";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 3; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.3 N=3";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.3 N=3";  % Legend Name for plots
% simulation(id).exp_name    = "EXP3N3";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 3; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.4 N=3";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.4 N=3";  % Legend Name for plots
% simulation(id).exp_name    = "EXP4N3";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 3; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% 
% simulation(id).name        = "EKF 0.1s N=4";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s N=4";  % Legend Name for plots
% simulation(id).exp_name    = "EXP0N4";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 2; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.1 N=4";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.1 N=4";  % Legend Name for plots
% simulation(id).exp_name    = "EXP1N4";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 4; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;
% 
% simulation(id).name        = "EKF 0.1s DP 0.2 N=4";  % Name of the experiment.
% simulation(id).plot_name   = "EKF 0.1s DP 0.2 N=4";  % Legend Name for plots
% simulation(id).exp_name    = "EXP2N4";      % Name experiment for slx, script and folder results
% simulation(id).simOn       = 0;     % if no sim, load data from file, but if data no exist, run simulation
% simulation(id).showSimOn   = 0;     % See environment running
% simulation(id).storeData   = 0;     % Store data on the folder experiment
% simulation(id).storeVid    = 0;     % Automatic video store
% simulation(id).T           = 0.1; % Period - seg
% simulation(id).N           = 4; % Period - multiplos de T
% simulation(id).data        = [];
% simulation(id).J1          = 0;
% simulation(id).J2          = 0;
% simulation(id).J3          = 0;
% simulation(id).line        = ".";
% simulation(id).color       = '#0082BD';
% id = id + 1;

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% NO STEPS AHEAD AND WITH +++++ DUALRATE %
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

simulation(id).name        = "DREKF 0.1s DP 0.1 N=2";  % Name of the experiment.
simulation(id).plot_name   = "DREKF 0.1s DP 0.1 N=2";  % Legend Name for plots
simulation(id).exp_name    = "EXP1N2DR";      % Name experiment for slx, script and folder results
simulation(id).simOn       = 1;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 1;     % See environment running
simulation(id).storeData   = 1;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = 0.1; % Period - seg
simulation(id).N           = 2; % Period - multiplos de T
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;

simulation(id).name        = "DREKF 0.1s DP 0.1 N=2";  % Name of the experiment.
simulation(id).plot_name   = "DREKF 0.1s DP 0.1 N=2";  % Legend Name for plots
simulation(id).exp_name    = "EXP1N2DR";      % Name experiment for slx, script and folder results
simulation(id).simOn       = 1;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 1;     % See environment running
simulation(id).storeData   = 1;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = 0.1; % Period - seg
simulation(id).N           = 2; % Period - multiplos de T
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;

simulation(id).name        = "DREKF 0.1s DP 0.1 N=2";  % Name of the experiment.
simulation(id).plot_name   = "DREKF 0.1s DP 0.1 N=2";  % Legend Name for plots
simulation(id).exp_name    = "EXP1N2DR";      % Name experiment for slx, script and folder results
simulation(id).simOn       = 1;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 1;     % See environment running
simulation(id).storeData   = 1;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = 0.1; % Period - seg
simulation(id).N           = 2; % Period - multiplos de T
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;

simulation(id).name        = "DREKF 0.1s DP 0.1 N=2";  % Name of the experiment.
simulation(id).plot_name   = "DREKF 0.1s DP 0.1 N=2";  % Legend Name for plots
simulation(id).exp_name    = "EXP1N2DR";      % Name experiment for slx, script and folder results
simulation(id).simOn       = 1;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 1;     % See environment running
simulation(id).storeData   = 1;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = 0.1; % Period - seg
simulation(id).N           = 2; % Period - multiplos de T
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;

simulation(id).name        = "DREKF 0.1s DP 0.1 N=2";  % Name of the experiment.
simulation(id).plot_name   = "DREKF 0.1s DP 0.1 N=2";  % Legend Name for plots
simulation(id).exp_name    = "EXP1N2DR";      % Name experiment for slx, script and folder results
simulation(id).simOn       = 1;     % if no sim, load data from file, but if data no exist, run simulation
simulation(id).showSimOn   = 1;     % See environment running
simulation(id).storeData   = 1;     % Store data on the folder experiment
simulation(id).storeVid    = 0;     % Automatic video store
simulation(id).T           = 0.1; % Period - seg
simulation(id).N           = 2; % Period - multiplos de T
simulation(id).data        = [];
simulation(id).J1          = 0;
simulation(id).J2          = 0;
simulation(id).J3          = 0;
simulation(id).line        = ".";
simulation(id).color       = '#0082BD';
id = id + 1;

% Conclusiones en este punto,
% el parametro epsilon tiene efecto directo en cuanto la probabilidad de
% dropout epsilon = 0.05 -> DP = 0.3 es totalmente inestable.
% En cuanto el parametro epsilon crece a 0.1 -> comienza a mostrar un
% comportamiento inestable en DP = 0.4 y se vuelve inestable en DP = 0.6.

% Simulation informations
SIM_range = [1:length(simulation)];
SIM_N = max(SIM_range);

%%
disp('Running simulations ...');

for i=SIM_range
    disp('--------------------------------------------------------------');
    disp(simulation(i).name);
    
    folder_path = join([file_path_exp, simulation(i).exp_name, file_path_traj, num2str(Traj_id)], "");
    if ~exist(folder_path, 'dir')
       mkdir(folder_path)
    end
    
    data_path = join([folder_path, file_path_data], "");
    if isfile(data_path)
        load(data_path);
        simulation(i).data = data;
    else
        disp('No simulation data');
        simulation(i).simOn = 1;
    end
    
    video_path = join([folder_path, file_path_vid, "_", simulation(i).exp_name], "");
    if and(~isfile(video_path), simulation(i).storeVid == 1)
        disp('No video');
        simulation(i).simOn = 1;
        simulation(i).showSimOn = 1;
    end
    
    if simulation(i).simOn == 1
        
        clear packet_CA_BUS packet_SC_BUS
        run(join(["script_", simulation(i).exp_name], ""))
        sim_path = join([simulation(i).exp_name, file_path_sim_ext], "");
        open_system(sim_path, 'loadonly')
        
        warning('off','sm:sli:setup:compile:LocalSolverNotSupported')
        warning('off','sm:sli:setup:compile:SteadyStateStartNotSupported')
        
        if simulation(i).showSimOn == 1
            set_param(convertStringsToChars(simulation(i).exp_name), 'SimMechanicsOpenEditorOnUpdate', 'on')
        else 
            set_param(convertStringsToChars(simulation(i).exp_name), 'SimMechanicsOpenEditorOnUpdate', 'off')
        end
                
        disp("Simulating...");

        SIM_CTRL_Period_T = simulation(i).T;
        T = simulation(i).T;
        N = simulation(i).N;
        SIM_CTRL_Period_N = simulation(i).N;
        sim(simulation(i).exp_name, 'StartTime', '0', 'StopTime', num2str(SIM_simulation_time));
        runIDs = Simulink.sdi.getAllRunIDs;
        runID = runIDs(end);
        
        disp("End simulation");
        
        if simulation(i).storeData == 1
            disp("Storing simulation data in progress");
            data = Simulink.sdi.exportRun(runID);
            simulation(i).data = data;
            save(data_path, 'data');
            disp("Stored simulation data");
        end
        
        if simulation(i).storeVid == 1
            disp("Storing simulation video in progress");
            video_path = join([folder_path, file_path_vid, "_", simulation(i).exp_name], "");
            smwritevideo(simulation(i).exp_name, video_path, ...
                'PlaybackSpeedRatio', vid_speedRatio, 'FrameRate', vid_fps, 'FrameSize', vid_res);
            disp("Stored simulation video");
            pause(SIM_simulation_time);
        end
        
        save_system(sim_path)
    end
    disp('--------------------------------------------------------------');
end
disp('End simulations');
% No hay forma programatica de cerrar el Mechanics Explorer
general_experiment_path = join([file_path_exp, file_path_traj, num2str(Traj_id)], "");
if ~exist(general_experiment_path, 'dir')
   mkdir(general_experiment_path)
end
save(join([general_experiment_path, '\', 'simulation.mat'], ""), 'simulation');

%%
% close all;
% load('simulation.mat')

% % Simulation informations
% SIM_range = [1:28];
% SIM_N = max(SIM_range);

%%%%%%%%%%%%%%%%%%%%%%%%%%
% Colors
Red = [1, 0, 0];
LowGreen = [40/255, 1, 0];
Purple = [90/255, 0, 1];
Orange = [1, 160/255, 0];
Blue = [0, 117/255, 1];
Magenta = [1 0 1];
%%%%%%%%%%%%%%%%%%%%%%%%%%

disp('-------------------------------------------');

fprintf("\n");

fprintf("ÍNDICE DE COSTES");
fprintf("\n");

Lmax = zeros(SIM_N, 1);
for i=SIM_range
    data = simulation(i).data;
    
    end_ref_est_E = get(data,'end_ref').Values.Data;

    L = find(end_ref_est_E, 1, 'first') + 15;
    if(isempty(L))
       L = length(end_ref_est_E);
       fprintf("\n");
       disp(simulation(i).name + " - Caution: The simulation has not reached all references");
    end

    if(L > length(end_ref_est_E))
       L = length(end_ref_est_E);
    end

    Lmax(i) = L;   
end

% Lmax = zeros(SIM_N, 1); 
% for i=SIM_range
%     data = simulation(i).data;
%     X_real  = get(data,'pose_real').Values.Data(:,1); 
%     Lmax(i) = length(X_real);
% end

o = 2;
modelNames = [];
% f = figure;
for k=SIM_range
% L2 Norm
% https://mathworld.wolfram.com/L2-Norm.html
    
data = simulation(k).data;

X_real  = get(data,'pose_real').Values.Data(:,1); 
Y_real  = get(data,'pose_real').Values.Data(:,2); 

distbuena_est = zeros(1,length(X_real));
for i=1:length(X_real)
    distbuena_est(i) = 100000;
    for j=1:length(Traj_ref)
        distbuena_est(i) = min(distbuena_est(i), sqrt((X_real(i) - Traj_ref(j, 1))^2 + (Y_real(i) - Traj_ref(j, 2))^2));
    end
end

simulation(k).J1 = sum(distbuena_est)/Lmax(k);
simulation(k).J2 = max(distbuena_est);
simulation(k).J3 = (Lmax(k) - 1) * simulation(k).T;

% X_real  = get(data,'pose_real').Values.Data(:,1); 
% Y_real  = get(data,'pose_real').Values.Data(:,2); 
% X_est  = get(data,'pose_est').Values.Data(:,1); 
% Y_est  = get(data,'pose_est').Values.Data(:,2); 
% 
% distbuena_est = zeros(1,Lmax(k));
% for i=1:Lmax(k)
%     distbuena_est(i) = sqrt((X_real(i) - X_est(i))^2 + (Y_real(i) - Y_est(i))^2);
% end
% 
% simulation(k).J4 = sum(distbuena_est)/Lmax(k);
% simulation(k).J5 = max(distbuena_est);
end
% legend(modelNames);

for k=flip(SIM_range)
simulation(k).J1 = simulation(k).J1 / simulation(1).J1;
simulation(k).J2 = simulation(k).J2 / simulation(1).J2;
simulation(k).J3 = simulation(k).J3 / simulation(1).J3;
end

fprintf("\n");
fprintf("--- Índice de coste J1 ---\n");
J1_table = zeros(SIM_N, 2);
for k=SIM_range
fprintf("%28s \t|=> %.3f\n", simulation(k).name, simulation(k).J1);
J1_table(k, 1) = k;
J1_table(k, 2) = simulation(k).J1;
end

fprintf("\n");
fprintf("--- Índice de coste J2 ---\n");
J2_table = zeros(SIM_N, 2);
for k=SIM_range
fprintf("%28s \t|=> %.3f\n", simulation(k).name, simulation(k).J2);
J2_table(k, 1) = k;
J2_table(k, 2) = simulation(k).J2;
end

fprintf("\n");
fprintf("--- Índice de coste J3 ---\n");
J3_table = zeros(SIM_N, 2);
for k=SIM_range
fprintf("%28s \t|=> %.3f\n", simulation(k).name, simulation(k).J3);
J3_table(k, 1) = k;
J3_table(k, 2) = simulation(k).J3;
end

% fprintf("\n");
% fprintf("--- Índice de coste J4 ---\n");
% J4_table = zeros(SIM_N, 2);
% for k=SIM_range
% fprintf("%28s \t|=> %.3f\n", simulation(k).name, simulation(k).J4);
% J4_table(k, 1) = k;
% J4_table(k, 2) = simulation(k).J4;
% end
% 
% 
% fprintf("\n");
% fprintf("--- Índice de coste J5 ---\n");
% for k=SIM_range
% fprintf("%28s \t|=> %.3f\n", simulation(k).name, simulation(k).J5);
% J5_table(k, 1) = k;
% J5_table(k, 2) = simulation(k).J5;
% end

disp('-------------------------------------------');

fprintf("\n");

fprintf("ÍNDICE DE COSTES ORDENADOS (MENOR A MAYOR)");
fprintf("\n");


fprintf("\n");
fprintf("--- Índice de coste J1 ---\n");
J1_table = sortrows(J1_table, 2);
for k=SIM_range
i = int8(J1_table(k,1));
fprintf("%28s \t|=> %.3f\n", simulation(i).name, simulation(i).J1);
end

fprintf("\n");
fprintf("--- Índice de coste J2 ---\n");
J2_table = sortrows(J2_table, 2);
for k=SIM_range
i = int8(J2_table(k,1));
fprintf("%28s \t|=> %.3f\n", simulation(i).name, simulation(i).J2);
end

fprintf("\n");
fprintf("--- Índice de coste J3 ---\n");
J3_table = sortrows(J3_table, 2);
for k=SIM_range
i = int8(J3_table(k,1));
fprintf("%28s \t|=> %.3f\n", simulation(i).name, simulation(i).J3);
end

% fprintf("\n");
% fprintf("--- Índice de coste J4 ---\n");
% J4_table = sortrows(J4_table, 2);
% for k=SIM_range
% i = int8(J4_table(k,1));
% fprintf("%28s \t|=> %.3f\n", simulation(i).name, simulation(i).J4);
% end
% 
% fprintf("\n");
% fprintf("--- Índice de coste J5 ---\n");
% J5_table = sortrows(J5_table, 2);
% for k=SIM_range
% i = int8(J5_table(k,1));
% fprintf("%28s \t|=> %.3f\n", simulation(i).name, simulation(i).J5);
% end