function [w, i, im] = motor_sim(u, Ts, P, idx)
%MOTOR_SIM  Simula UN motor con la rueda en el aire (sin robot) ante la tensión u(k).
%   Lm di/dt = u - R i - Ke w ;  J dw/dt = Kt i - tc tanh(w/0.1) - b w
%   im(k): corriente MEDIA en el periodo (lo que ve un sensor que promedia).
%   idx (opcional): usa Ke y tc del motor idx (1..4) para ver la dispersión.
M = P.mot;
if nargin >= 4 && ~isempty(idx), M.Ke = M.Ke_i(idx); M.tc = M.tc_i(idx); M.J = M.J_i(idx); end
n = numel(u); w = zeros(n,1); i = zeros(n,1); im = i; x = [0;0];
h = 2.5e-4; ns = max(1, round(Ts/h)); h = Ts/ns;
f = @(x,uk) [ (M.Kt*x(2) - M.tc*tanh(x(1)/0.1) - M.b*x(1))/M.J ;
              (uk - M.R*x(2) - M.Ke*x(1))/M.Lm ];
for k = 1:n
    w(k) = x(1); i(k) = x(2);
    for s = 1:ns
        k1 = f(x,u(k)); k2 = f(x+h/2*k1,u(k)); k3 = f(x+h/2*k2,u(k)); k4 = f(x+h*k3,u(k));
        x = x + h/6*(k1+2*k2+2*k3+k4);
        im(k) = im(k) + x(2)/ns;
    end
end
end
