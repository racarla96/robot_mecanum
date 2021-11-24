exp = readmatrix("exp1.csv");

ti = 28;
t = (exp(:, 1) - ti) / 1000; % ms to s

Kv = mean(exp(:, 4))/4096

v = exp(:, 2) .* exp(:, 3) * Kv;
u = exp(:, 2) .* exp(:, 3);

cu = (exp(:, 2) .* (exp(:, 5) - 10)) / 1000;
w = exp(:, 6);

cu = min(0.12, max(-0.12, cu));

in_ts = timeseries(u, t);
out_ts = timeseries(w, t);
out2_ts = timeseries(cu, t); 