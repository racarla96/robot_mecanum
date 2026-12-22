function J = error_motor(p, R, Kt, Ts, u, duty, wm, im)
%ERROR_MOTOR  Coste del ajuste del motor (ver herramientas/reidentificar_motor.m).
%   p = [Ke, J, Lm, tc, b]. Error normalizado en velocidad y en corriente de batería.
Ke = p(1); Jm = p(2); Lm = p(3); tc = p(4); b = p(5);
Ac = [-b/Jm, Kt/Jm; -Ke/Lm, -R/Lm];
Bc = [0, 1/Jm; 1/Lm, 0];                 % entradas [u; -tc*sign(w)]
Md = expm([Ac Bc; zeros(2,4)]*Ts);
Ad = Md(1:2,1:2); Bd = Md(1:2,3:4);
n = numel(u); x = [0;0]; ws = zeros(n,1); is = ws;
for k = 1:n
    ws(k) = x(1); is(k) = x(2);
    x = Ad*x + Bd*[u(k); -tc*tanh(x(1)/0.1)];
end
J = mean(((ws - wm)/17).^2) + 0.25*mean(((duty.*is - im)/0.2).^2);
end
