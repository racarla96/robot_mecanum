function x = robot_paso(x, u, P, modelo, Ts, h)
%ROBOT_PASO  Integra el modelo continuo durante Ts con u constante (retenedor de orden 0).
%   Runge-Kutta 4 de paso fijo h (por defecto 0.25 ms). Paso fijo para que el
%   resultado sea idéntico en MATLAB y Octave y para imitar el muestreo real.
if nargin < 6, h = 2.5e-4; end
n = max(1, round(Ts/h)); h = Ts/n;
for k = 1:n
    k1 = robot_rhs(x,          u, P, modelo);
    k2 = robot_rhs(x + h/2*k1, u, P, modelo);
    k3 = robot_rhs(x + h/2*k2, u, P, modelo);
    k4 = robot_rhs(x + h*k3,   u, P, modelo);
    x  = x + h/6*(k1 + 2*k2 + 2*k3 + k4);
end
end
