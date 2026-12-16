close all;
clear all;

T = 0.1;

datos = readmatrix("sample_1.csv");
TV = [0:0.1:(6200-1)*T];
RTT = (datos(1:6200,4))/1000;

% TV = [0:0.1:(10000-1)*T];
% RTT = (datos(:,4))/1000;

% datos = readmatrix("sample_2.csv");
% TV = [0:0.1:(4000-1)*T];
% RTT = (datos(1:4000,4))/1000;



% figure;
% plot(TV,RTT);

% return
% 
% figure;
% histogram(RTT, 'Normalization', 'probability');
% eta = median(RTT);
% phi = mean(RTT)-eta;
% hold on;
% X = [0:0.001:max(RTT)];
% Y = exppdf(X, 1/phi);
% plot(X+eta,Y);

figure;
histogram(RTT, 'Normalization', 'probability');
eta = median(RTT);
phi = mean(RTT)-eta;
hold on;
X = [eta:0.001:max(RTT)];
Y = (1/phi)*exp(-(X-eta)/phi);
plot(X,Y);

% % figure;
% % histogram(RTT, 'Normalization', 'probability');
% % hold on;
% % pd_gamma = fitdist(RTT, 'Gamma')
% X = [0:0.001:max(RTT)];
% % Y = pdf(pd_gamma, X);
% % plot(X, Y);
% pd = makedist('Gamma','a',1.8,'b',0.9)
% Y = pdf(pd, X);
% plot(X+min(RTT), Y, 'r');
% 
% ax = axis;
% ax(2) = 30
% axis(ax);
% 
% xlabel("time (ms)");
% ylabel("Number of packets (Normalized)");
% 
% legend("Histogram","Delay-Exponential","Delay-Gamma");