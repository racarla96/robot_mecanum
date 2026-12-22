function dx = robot_rhs(x, u, P, modelo)
%ROBOT_RHS  Ecuaciones dinámicas completas del robot (chasis + 4 ruedas + 4 motores).
%
%   x = [X; Y; th; vx; vy; wz; w1..w4; i1..i4]   (14 estados)
%       X,Y,th : pose en el mundo
%       vx,vy,wz : velocidad del cuerpo (ejes del robot)
%       w_i : velocidad de cada rueda [rad/s]   i_i : corriente de cada motor [A]
%   u = tensiones aplicadas a los 4 motores [V] (4x1)
%   modelo = 'sin_deslizamiento' (ligadura ideal rueda-suelo)
%          | 'deslizamiento'     (fuerza de contacto con rozamiento de Coulomb suavizado)
%
%   Motor (eje de salida):  Lm di/dt = u - R i - Ke w
%                           tau_m    = Kt i - tc*tanh(w/0.1) - b w
%
%   --- Modelo sin deslizamiento (Lagrange con cuasi-velocidades) ---
%     (Mb + Jw/r^2 J'J) nu' = (1/r) J' tau_m + [m wz vy; -m wz vx; 0]
%     y las ruedas quedan ligadas: w = J nu / r.
%
%   --- Modelo con deslizamiento ---
%     Cada rodillo sólo transmite fuerza en la dirección n_i perpendicular a
%     su eje (a 45º). La velocidad de deslizamiento en esa dirección es
%         s_i = (J_i nu - r w_i)/sqrt(2)
%     y la fuerza de rozamiento f_i = mu N tanh(s_i/eps) se opone a ella:
%         cuerpo :  Mb nu' = -(1/sqrt(2)) J' f + [m wz vy; -m wz vx; 0]
%         rueda  :  Jw w_i' = tau_m,i + (r/sqrt(2)) f_i
%     Si s = 0 (sin deslizar) se recupera el modelo anterior.

J  = mecanum_J(P);
r  = P.r;  M = P.mot;
th = x(3); nu = x(4:6); w = x(7:10); i = x(11:14);

% Cinemática de la pose (cuerpo -> mundo)
dpose = [cos(th)*nu(1) - sin(th)*nu(2);
         sin(th)*nu(1) + cos(th)*nu(2);
         nu(3)];

% Motor
tau = M.Kt.*i - M.tc.*tanh(w/0.1) - M.b.*w;      % .* : admite parámetros por rueda (4x1)
di  = (u - M.R.*i - M.Ke.*w) ./ M.Lm;

cor = [ P.m*nu(3)*nu(2); -P.m*nu(3)*nu(1); 0 ];   % términos centrípetos/Coriolis
Mb  = diag([P.m P.m P.Iz]);

switch modelo
    case 'sin_deslizamiento'
        Mt  = Mb + (mean(M.J)/r^2)*(J'*J);
        dnu = Mt \ (J'*tau/r + cor);
        dw  = J*dnu/r;                 % ruedas ligadas al cuerpo
    case 'deslizamiento'
        s   = (J*nu - r*w)/sqrt(2);
        f   = P.cont.mu*P.cont.N*tanh(s/P.cont.eps);
        dnu = Mb \ (-(J'*f)/sqrt(2) + cor);
        dw  = (tau + r*f/sqrt(2)) ./ M.J;
    otherwise
        error('modelo desconocido: %s', modelo);
end
dx = [dpose; dnu; dw; di];
end
