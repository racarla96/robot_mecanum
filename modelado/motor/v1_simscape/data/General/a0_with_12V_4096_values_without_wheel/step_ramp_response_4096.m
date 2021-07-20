close all;
clear all;

load('step_ramp_response_4096.mat')

tt = tvec/1000;
plot(tt, in_V, "-.");
hold on;
plot(tt, out_pos, "-.");
plot(tt, out_vel, "-.");

ramp_it = 4.021;

i_idx =  1;
m_idx = 100;
f_idx = length(out_vel);

m1 = polyfit(tvec(m_idx:f_idx)/1000, out_pos(m_idx:f_idx), 1);


% Display evaluated equation y = m*x + b
% disp(['Equation is y = ' num2str(m(1)) '*x + ' num2str(m(2))])
% Evaluate fit equation using polyval
y_est = polyval(m1, tt);
% Add trend line to plot
hold on
plot(tt, y_est,'r-.')

xline(ramp_it)

m2 = m1;
m2(2) = -m2(1) * ramp_it;

y_est = polyval(m2, tt);
% Add trend line to plot
hold on
plot(tt, y_est,'c-.')

yline(20);

yp = 20;

K = m1(1)/in_V(f_idx)
t = ((yp - m1(2))/m1(1)) - ((yp - m2(2))/m2(1))


