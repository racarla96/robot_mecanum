%% CLEAN ALL
clear all   % CLEAN WORKSPACE
close all   % CLOSE ALL FIGURES
clc         % CLEAR COMMAND WINDOW 

%% BERNOULLI DISTRIBUTION PARAMETERS
P = 0.1;
SEED = 4000;

%% SIMULATION
T = 0.1; % PERIODIC EVENT
sim_out = sim("SL0_B1_DROP_ANALYSIS.slx");

%% ANALYSIS
sim_drop_data = sim_out.drop_data;
C = categorical(sim_drop_data,[1 0],{'EVENT','DROP'});

figure;
histogram(C, 'BarWidth', 0.1, 'Normalization', 'probability')
ylabel("Probability");