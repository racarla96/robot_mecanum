clear all;
close all;

% Experiment 1
exp = readmatrix("exp1.csv");

% Sample frequency = 1/(Sample time);
fs = 1000;

e1_ti = 10;
e1_t = (exp(:,1) - e1_ti) / 1000; % ms to s

% Sensor 1
e1_s1_k = 4.5;
e1_s1 = exp(:,2) * e1_s1_k;
e1_s1_lpf = lowpass(e1_s1, 1, fs);
 
% Sensor 2
e1_off_s2 = 17;
e1_s2 = exp(:,3) - e1_off_s2;
e1_s2_lpf = lowpass(e1_s2, 1, fs);

e1_s3 = exp(:,4);


% Experiment 2 with wheel load 
exp = readmatrix("exp2.csv");

e2_e1_t_shift = -10;
e2_t = (exp(:,1) + e2_e1_t_shift) / 1000; % ms to s

% Sensor 1
e2_s1_k = 4.5;
e2_s1 = exp(:,2) * e2_s1_k;
e2_s1_lpf = lowpass(e2_s1, 1, fs);
 
% Sensor 2
e2_off_s2 = 17;
e2_s2 = exp(:,3) - e2_off_s2;
e2_s2_lpf = lowpass(e2_s2, 1, fs);
% 
% figure;
% hold on;
% plot(e1_t, e1_s1_lpf);
% plot(e2_t, e2_s1_lpf);
% plot(e1_t, e1_s2);
% plot(e2_t, e2_s2);
% plot(e1_t, e1_s2_lpf);
% plot(e2_t, e2_s2_lpf);
% legend("exp 1 sensor 1 lpf", "exp 2 sensor 1 lpf", "exp 1 sensor 2", "exp 2 sensor 2", "exp 1 sensor 2 lpf", "exp 2 sensor 2 lpf");

figure;
hold on;
plot(e1_t, e1_s1_lpf);
plot(e2_t, e2_s1_lpf);
plot(e1_t, e1_s2);
plot(e2_t, e2_s2);
% plot(e1_t, e1_s2_lpf);
% plot(e2_t, e2_s2_lpf);
legend("exp 1 sensor 1 lpf", "exp 1 sensor 2", "exp 1 sensor 2 lpf");


e2_s3 = exp(:,4);
figure;
hold on;
plot(e1_t, e1_s3);
plot(e2_t, e2_s3);
