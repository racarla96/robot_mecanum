function [nu, info] = nominal_con_rodeo(pose, nominal, obs, rrob, ganancia)
%NOMINAL_CON_RODEO  Añade al nominal un término tangencial cerca de los obstáculos.
%   Rompe el equilibrio no deseado de la CBF (meta detrás de un obstáculo):
%   empuja en la dirección perpendicular a (p - c), con peso que crece al
%   acercarse. No afecta a la seguridad, que la sigue garantizando la CBF.
[~, info] = nominal(pose);
v = info.v; p = pose(1:2);
for i = 1:numel(obs)
    d = p - obs(i).c; n = norm(d); D = obs(i).R + rrob;
    w = max(0, 1 - (n - D)/0.5);                  % activo a menos de 0,5 m del borde
    v(1:2) = v(1:2) + ganancia*w*[-d(2); d(1)]/n;  % siempre gira hacia el mismo lado
end
th = pose(3);
nu = [[cos(th) sin(th); -sin(th) cos(th)]*v(1:2); v(3)];
info.v = v;
end
