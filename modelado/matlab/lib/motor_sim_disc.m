function [w, i] = motor_sim_disc(u, Ts, M)
%MOTOR_SIM_DISC  Simulación rápida de un motor (rueda en el aire) con discretización exacta.
%   La parte lineal se discretiza con expm (retenedor de orden 0) y la fricción
%   de Coulomb entra como una entrada más, retenida en cada periodo. Es la
%   misma aproximación que usa el ajuste (lib/error_motor.m) y es cientos de
%   veces más rápida que motor_sim.m: sirve para series largas como el chirp.
%   M: estructura con R, Lm, Kt, Ke, J, b, tc (P.mot o la de un motor concreto).
Ac = [-M.b/M.J, M.Kt/M.J; -M.Ke/M.Lm, -M.R/M.Lm];
Bc = [0, 1/M.J; 1/M.Lm, 0];                 % entradas [u; -tc*sign(w)]
Md = expm([Ac Bc; zeros(2,4)]*Ts);
Ad = Md(1:2,1:2); Bd = Md(1:2,3:4);
n = numel(u); x = [0;0]; w = zeros(n,1); i = w;
for k = 1:n
    w(k) = x(1); i(k) = x(2);
    x = Ad*x + Bd*[u(k); -M.tc*tanh(x(1)/0.1)];
end
end
