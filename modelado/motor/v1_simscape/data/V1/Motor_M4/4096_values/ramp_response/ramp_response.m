close all;
clear all;

% https://es.mathworks.com/matlabcentral/answers/327828-linear-fit-to-data

load('ramp_response.mat')

i_idx =  980;
m_idx = 1020;
f_idx = 1200;

m = polyfit(tvec(m_idx:f_idx)/1000, -out(m_idx:f_idx), 1);

figure;
plot(tvec(i_idx:f_idx)/1000, -out(i_idx:f_idx));
hold on;
% plot(tvec(i_idx:f_idx)/1000, in(i_idx:f_idx));

% Display evaluated equation y = m*x + b
% disp(['Equation is y = ' num2str(m(1)) '*x + ' num2str(m(2))])
% Evaluate fit equation using polyval
tt = [9.8:0.001:11]';
y_est = polyval(m, tt);
% Add trend line to plot
hold on
plot(tt, y_est,'r.','LineWidth',2)

m(2) = m(2) + 0.87;
y_est = polyval(m, tt);
% Add trend line to plot
hold on
plot(tt, y_est,'c.','LineWidth',2)
yline(3);

K = m(1)/in(f_idx)
t = 0.091;
