exp = readmatrix("exp1.csv");

ti = 0;
t = (exp(1000:5000, 1) - ti) / 1000; % ms to s
u = exp(1000:5000, 2) * 12;
s = exp(1000:5000, 4);
s_current = exp(1000:5000, 3) - 10;

in_ts = timeseries(u, t);
out_ts = timeseries(s, t);
out2_ts= timeseries(s_current, t); 

% figure;
% plot(t, u);
% hold on;
% plot(t, s);
