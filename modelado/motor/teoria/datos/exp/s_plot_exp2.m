clear all;
close all;

exp = readmatrix("exp2.csv");

% Sample frequency = 1/(Sample time);
fs = 1000;

ti = 12;
t = (exp(:,1) - ti) / 1000; % ms to s

% Sensor 1
s1_k = 4.5;
s1 = exp(:,2) * s1_k;
s1_lpf = lowpass(s1, 1, fs);
 
% Sensor 2
off_s2 = 17;
s2 = exp(:,3) - off_s2;
s2_lpf = lowpass(s2, 1, fs);

s3 = exp(:,4);

figure;
hold on;
% plot(t, s1);
plot(t, s2);
plot(t, s1_lpf);
plot(t, s3*50);


% 
% figure;
% plot(t, s3);