%% P02 - Saturación: del motor a la cinemática del robot
% Pregunta: ¿qué velocidades y aceleraciones del CUERPO puede conseguir el robot
% si cada motor tiene límites de tensión y de corriente?
%
% Cadena de límites:
%   (1) Tensión:  |u_i| <= Vbus                      -> |w_i| <= wmax  (régimen permanente)
%   (2) Corriente: |i_i| <= Imax (TB6612: 1,2 A cont., 3 A pico)
%                  como i ~ (u - Ke w)/R:  |u_i - Ke w_i| <= R Imax  -> límite de PAR / aceleración
%   (3) Rozamiento rueda-suelo: |f_i| <= mu N        -> límite de aceleración por tracción
%
% Velocidad: el conjunto de nu = [vx vy wz] con |J nu / r|_inf <= wmax es
%       Omega = { nu : |vx| + |vy| + (lx+ly)|wz| <= r wmax }     (OCTAEDRO)
% porque las 4 filas de J son todas las combinaciones de signo +-vx +-vy +-L wz
% con vx siempre positivo, y con el +- delante cubren las 8 caras.
%
% Aceleración (sin deslizar): Mt nu' = (1/r) J' tau, con |tau_i| <= tau_max
%       -> nu' pertenece a un ZONOTOPO (imagen lineal de la caja de pares).
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot(); J = mecanum_J(P); r = P.r; L = P.L; M = P.mot;

%% 1. Límite de velocidad de rueda y margen para el control
eta = 0.9;                % fracción usable: se deja un 10 % de tensión al PI
wmax = P.wmax; wu = eta*wmax;
fprintf('wmax (12 V, vacío)      = %.2f rad/s  -> v = %.3f m/s\n', wmax, r*wmax);
fprintf('wmax usable (%.0f %%)     = %.2f rad/s  -> v = %.3f m/s\n', 100*eta, wu, r*wu);
fprintf('Por qué dejar margen: si la referencia pide justo wmax, el PI no tiene\n');
fprintf('tensión para corregir perturbaciones y el integrador se carga (windup).\n\n');

%% 2. El octaedro de velocidades del cuerpo
vm = r*wu;
Vtx = [ vm 0 0; -vm 0 0; 0 vm 0; 0 -vm 0; 0 0 vm/L; 0 0 -vm/L ];
fprintf('Vértices del octaedro: vx,vy max = %.3f m/s, wz max = %.2f rad/s (%.0f grados/s)\n', ...
    vm, vm/L, 180/pi*vm/L);
figure('Name','P02 Octaedro');
subplot(1,2,1);
K = convhulln(Vtx);
trisurf(K, Vtx(:,1), Vtx(:,2), Vtx(:,3), 'FaceColor', 'c', 'FaceAlpha', 0.5);
xlabel('v_x [m/s]'); ylabel('v_y [m/s]'); zlabel('\omega_z [rad/s]'); axis vis3d; grid on; view(35,25);
title('\Omega: velocidades admisibles del cuerpo');
% Velocidad máxima según la dirección (sin girar y girando)
subplot(1,2,2);
phi = linspace(0, 2*pi, 361);
for wz = [0 1 2]
    vmax = max(0, vm - L*abs(wz))./(abs(cos(phi)) + abs(sin(phi)));
    polar_xy(phi, vmax); hold on;
end
axis equal; grid on; xlabel('v_x [m/s]'); ylabel('v_y [m/s]');
legend('\omega_z = 0', '\omega_z = 1 rad/s', '\omega_z = 2 rad/s', 'location', 'southoutside');
title('Rapidez máxima según la dirección');
fprintf('Rapidez máxima: adelante/lateral %.3f m/s, diagonal %.3f m/s (%.0f %%)\n', ...
    vm, vm/sqrt(2), 100/sqrt(2));
fprintf('Girar "gasta" rapidez: cada 1 rad/s de giro quita %.3f m/s.\n\n', L);

%% 3. Recortar cada rueda vs escalar las cuatro
% Orden: avanzar en diagonal-izquierda girando, más rápido de lo posible.
nu_d = [0.6; 0.4; 1.0];
w_d  = cin_inversa(nu_d, P);
[w_rec] = saturar_ruedas(w_d, wu, 'recorte');
[w_esc, kesc] = saturar_ruedas(w_d, wu, 'escalado');
nu_rec = cin_directa(w_rec, P); nu_esc = cin_directa(w_esc, P);
ang = @(v) 180/pi*atan2(v(2), v(1));
fprintf('Orden nu = [%.2f %.2f %.2f]  -> ruedas [%5.1f %5.1f %5.1f %5.1f] rad/s (límite %.1f)\n', nu_d, w_d, wu);
fprintf('  recorte : nu = [%.3f %.3f %.3f], dirección %5.1f grados (pedida %5.1f), curvatura wz/|v| = %.2f (pedida %.2f)\n', ...
    nu_rec, ang(nu_rec), ang(nu_d), nu_rec(3)/norm(nu_rec(1:2)), nu_d(3)/norm(nu_d(1:2)));
fprintf('  escalado: nu = [%.3f %.3f %.3f], dirección %5.1f grados, curvatura %.2f, factor k = %.2f\n', ...
    nu_esc, ang(nu_esc), nu_esc(3)/norm(nu_esc(1:2)), kesc);
fprintf('  Además el recorte deja w fuera de Im(J): las ruedas "se pelean" y deslizan.\n');
fprintf('  Componente en el espacio nulo tras el recorte: %.2f rad/s (escalado: %.2f)\n\n', ...
    abs([-1 -1 1 1]*w_rec)/2, abs([-1 -1 1 1]*w_esc)/2);

% Trayectorias durante 3 s con cada estrategia
Ts = P.Ts; N = round(3/Ts); X = zeros(3, N, 3);
nus = [nu_d nu_rec nu_esc];
for c = 1:3
    for k = 1:N-1
        X(:,k+1,c) = X(:,k,c) + Ts*[rotz2(X(3,k,c))*nus(1:2,c); nus(3,c)];
    end
end
figure('Name','P02 Recorte vs escalado');
subplot(1,2,1); hold on; grid on; axis equal;
plot(X(1,:,1), X(2,:,1), 'k--'); plot(X(1,:,2), X(2,:,2), 'r'); plot(X(1,:,3), X(2,:,3), 'b');
legend('pedida (imposible)', 'recorte por rueda', 'escalado común', 'location', 'southoutside');
xlabel('X [m]'); ylabel('Y [m]'); title('Mismo comando, 3 s');
% Error de dirección según la dirección pedida (rapidez 1,5 veces el límite, sin giro)
subplot(1,2,2);
phis = linspace(0, pi/2, 91); err = zeros(size(phis));
for k = 1:numel(phis)
    v = 1.5*vm*[cos(phis(k)); sin(phis(k)); 0.5];
    nr = cin_directa(saturar_ruedas(cin_inversa(v,P), wu, 'recorte'), P);
    err(k) = 180/pi*(atan2(nr(2),nr(1)) - phis(k));
end
plot(180/pi*phis, err, 'r'); grid on; xlabel('dirección pedida [grados]');
ylabel('error de dirección [grados]'); title('Recorte: error de dirección (escalado: 0)');

%% 4. Efecto de la tensión de alimentación (batería)
fprintf('Tensión del bus -> rapidez máxima (adelante) usable\n');
for Vb = [6.6 7.4 8.4 9.9 11.1 12 12.6]
    wmx = (Vb - M.R*M.tc/M.Kt)/M.Ke;
    fprintf('  %5.1f V : %.3f m/s\n', Vb, eta*r*wmx);
end
fprintf('Con el buck-boost a 12 V el octaedro no cambia con la carga de la batería.\n');
fprintf('Sin él, (2S directa) el octaedro encoge un %.0f %% entre 8,4 V y 6,6 V: el MPC y\n', ...
    100*(1 - (6.6 - M.R*M.tc/M.Kt)/(8.4 - M.R*M.tc/M.Kt)));
fprintf('el Lyapunov con presupuesto deberían usar el poliedro con la tensión MEDIDA (INA219).\n\n');

%% 5. Límite de corriente: la banda de tensión
% El TB6612 no regula corriente (sólo protección térmica). Si el firmware la
% quiere limitar, la única forma es acotar la tensión alrededor de la fcem:
%      Ke w - R Imax  <=  u  <=  Ke w + R Imax
figure('Name','P02 Banda de tensión');
w = linspace(-wmax, wmax, 200); hold on;
for Im = [M.Imax M.Ipk]
    lo = max(-P.Vbus, M.Ke*w - M.R*Im); hi = min(P.Vbus, M.Ke*w + M.R*Im);
    patch([w fliplr(w)], [lo fliplr(hi)], 'b', 'FaceAlpha', 0.15, 'EdgeColor', 'b');
end
plot(w, M.Ke*w, 'k--'); plot([-wmax wmax], [P.Vbus P.Vbus], 'r', [-wmax wmax], -[P.Vbus P.Vbus], 'r');
grid on; xlabel('\omega rueda [rad/s]'); ylabel('u [V]');
title('Tensión admisible: |u| \leq Vbus y |u - K_e\omega| \leq R I_{max}');
legend('1,2 A', '3 A', 'fcem K_e\omega', 'location', 'northwest');
fprintf('Con 1,2 A la tensión sólo puede separarse %.2f V de la fcem: aceleración limitada.\n', M.R*M.Imax);

%% 6. Aceleraciones alcanzables (zonotopos)
% (a) Por par motor con límite de corriente (sin deslizamiento, robot parado):
Mt = diag([P.m P.m P.Iz]) + (M.J/r^2)*(J'*J);
for Im = [M.Imax M.Ipk]
    tmax = M.Kt*Im - M.tc;
    Zm = zono([0;0;0], Mt \ (J'*diag(tmax*ones(4,1))) / r);
    [~, hi] = zono_caja(Zm);
    fprintf('Aceleración máx. por motor (%.1f A): ax = %.2f, ay = %.2f m/s^2, alfa_z = %.1f rad/s^2\n', Im, hi);
end
% (b) Por tracción (rozamiento mu N por rueda, en la dirección del rodillo)
Mb = diag([P.m P.m P.Iz]);
Zt = zono([0;0;0], Mb \ (J'*diag(P.cont.mu*P.cont.N*ones(4,1))) / sqrt(2));
[~, hi] = zono_caja(Zt);
fprintf('Aceleración máx. por tracción (mu = %.1f): ax = %.2f, ay = %.2f m/s^2, alfa_z = %.1f rad/s^2\n', P.cont.mu, hi);
fprintf('Inercia efectiva: masa vista en x = %.1f kg (robot %.1f kg + motores reflejados %.1f kg)\n', ...
    Mt(1,1), P.m, Mt(1,1)-P.m);
fprintf('  -> la inercia del rotor reflejada por la reductora 70:1 DOMINA la dinámica.\n');
figure('Name','P02 Aceleraciones'); hold on; grid on; axis equal;
Zm = zono([0;0;0], Mt \ (J'*diag((M.Kt*M.Ipk - M.tc)*ones(4,1))) / r);
zono_dibujar(Zm, [1 2], 'FaceColor', 'b');
zono_dibujar(Zt, [1 2], 'FaceColor', 'r');
xlabel('a_x [m/s^2]'); ylabel('a_y [m/s^2]');
legend('por par motor (3 A)', 'por tracción (\mu N)', 'location', 'southoutside');
title('Aceleraciones alcanzables (\omega_z = 0, proyección)');
