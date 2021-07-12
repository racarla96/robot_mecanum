clear all;
close all;

% load('io_response.mat')
% load('step_ramp_response_2048.mat')
% load('step_ramp_response_4096.mat')
load('step_stairs_response.mat')

% out_pos = -out_pos;

tvec_s = tvec/1000; % miliseconds to seconds
in_U_ts = timeseries(in_U, tvec_s);
in_V_ts = timeseries(in_V, tvec_s);
out_pos_ts = timeseries(out_pos, tvec_s);
out_vel_ts = timeseries(out_vel, tvec_s);