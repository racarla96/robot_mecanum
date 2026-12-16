close all;
clear all;

load('io_response.mat')

figure;
plot(in_V, out_vel, ".");
xlabel("Voltage (V)");
ylabel("Angular Velocity (rad/s)");
title("Input Output Response");
grid on;

clear all;

step_ramp_response_2048_to_timeseries

figure;
plot(in_V_ts, ".");
hold on;
plot(out_vel_ts, ".");
ylabel("Output");
legend("Voltage (V)", "Ang. Vel. (rad/s)", 'Location', 'southeast');
title("Step Output Response");
grid on;

clear all;

step_ramp_response_4096_to_timeseries

figure;
plot(in_V_ts, ".");
hold on;
plot(out_vel_ts, ".");
ylabel("Output");
legend("Voltage (V)", "Ang. Vel. (rad/s)", 'Location', 'southeast');
title("Step Output Response");
grid on;


