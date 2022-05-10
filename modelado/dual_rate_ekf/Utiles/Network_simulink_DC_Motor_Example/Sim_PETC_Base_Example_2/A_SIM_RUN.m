%% CLEAN ALL
clear all   % CLEAN WORKSPACE
close all   % CLOSE ALL FIGURES
clc         % CLEAR COMMAND WINDOW 

%% BASE PARAMETERS
T = 0.1; % Control base period [s]
TG = 0.0001;

%% Motor Model
AA_MOTOR_MODEL
%% KALMAN FILTER VARIABLES
KF_Q = 1; KF_R = 10; KF_N = 0;