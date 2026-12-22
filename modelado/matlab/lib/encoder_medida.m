function [w_med, cuentas] = encoder_medida(theta_rueda, cuentas_prev, P)
%ENCODER_MEDIDA  Velocidad medida como lo hace el Arduino: diferencia de cuentas / Ts.
%   theta_rueda: ángulo acumulado de cada rueda [rad] (4x1)
%   Resolución: 2*pi/(cpr*Ts) = 0,056 rad/s con 4480 cuentas y 40 Hz.
cuentas = floor(theta_rueda*P.cpr/(2*pi));
w_med = (cuentas - cuentas_prev)*2*pi/(P.cpr*P.Ts);
end
