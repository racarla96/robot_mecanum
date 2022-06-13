%% CLEAN ALL
clear all   % CLEAN WORKSPACE
close all   % CLOSE ALL FIGURES
clc         % CLEAR COMMAND WINDOW 

%% DELAY EXPONENTIAL DISTRIBUTION PARAMETERS
ETA = 0.05;
PHI = 0.08;
SEED = 6000;

%% SIMULATION
T = 0.1; % PERIODIC EVENT
sim_out = sim("SL0_A1_DELAY_ANALYSIS.slx");

%% ANALYSIS
sim_delay_data = sim_out.delay_data.Data(2:end); % Removing the first element

figure;
histogram(sim_delay_data, 'Normalization', 'probability');
ylabel("Probability");