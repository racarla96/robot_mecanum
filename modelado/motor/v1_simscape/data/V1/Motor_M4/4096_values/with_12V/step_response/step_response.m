close all;
clear all;

load('step_response.mat')

figure;
plot(time, in/max(in));
hold on;
plot(time, out/max(out));