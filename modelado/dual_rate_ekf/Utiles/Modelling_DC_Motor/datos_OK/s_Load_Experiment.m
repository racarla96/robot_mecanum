% D = readmatrix("experimento_10ms_12V_OL.csv");
% D = readmatrix("experimento_10ms_9V_OL.csv");
% D = readmatrix("experimento_10ms_6V_OL.csv");

% D = readmatrix("experimento_10ms_12V_OL_WHEEL.csv");
% D = readmatrix("experimento_10ms_9V_OL_WHEEL.csv");
D = readmatrix("experimento_10ms_6V_OL_WHEEL.csv");

T = [0:0.01:(length(D)-1)*0.01];
IN_V = timeseries(D(:,1), T);
OUT_W = timeseries(D(:,2), T);
OUT_I = timeseries(D(:,5)/1000.0, T);