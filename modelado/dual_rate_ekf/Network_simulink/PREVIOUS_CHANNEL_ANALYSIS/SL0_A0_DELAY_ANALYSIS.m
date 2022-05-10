%% CLEAN ALL
clear all   % CLEAN WORKSPACE
close all   % CLOSE ALL FIGURES
clc         % CLEAR COMMAND WINDOW 

%% DELAY EXPONENTIAL DISTRIBUTION PARAMETERS
ETA = 0;
PHI = 0.1;
SEED = 4000;

%% SIMULATION
T = 0.1; % PERIODIC EVENT
sim_out = sim("SL0_A1_DELAY_ANALYSIS.slx");

%% ANALYSIS
sim_delay_data = sim_out.delay_data.Data(2:end); % Removing the first element

figure;
histogram(sim_delay_data, 'Normalization', 'probability');
ylabel("Probability");