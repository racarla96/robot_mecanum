%% P07 - Análisis de alcanzabilidad
% Tres preguntas prácticas:
%   1) ¿A dónde puede llegar el robot en T segundos? (conjunto alcanzable)
%   2) Si las ruedas no hacen exactamente lo que se les pide (PI, dispersión
%      entre motores, deslizamiento), ¿cuánto se puede desviar el robot de la
%      trayectoria? (tubo de error con ZONOTOPOS)
%   3) ¿Cuánto margen del octaedro hay que reservar a la realimentación para
%      que el controlador nunca sature? (ajuste de rho en p05 y "tube MPC")
%
% Zonotopo: Z = {c + G xi : |xi|_inf <= 1}. Son cerrados frente a A*Z y a la suma
% de Minkowski, que es justo lo que necesita un sistema lineal con perturbación
% acotada:     R_{k+1} = A R_k (+) W      (lib/zono_*.m, sin toolboxes)
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot(); J = mecanum_J(P); r = P.r;
eta = 0.9; wu = eta*P.wmax; vm = r*wu; Lg = P.L;
[A, b] = limites_cuerpo(P, wu);

%% 1. Conjunto alcanzable en T segundos (cinemático)
% (a) Sin girar (th = 0 fijo): exactamente T*Omega_xy -> rombo de radio vm*T.
% (b) Pudiendo girar: el robot puede orientar su eje "rápido" (x o y) hacia
%     donde quiere ir, pero girar consume parte del octaedro. Se estima por
%     Monte Carlo con entradas constantes a trozos en el borde del octaedro.
T = 1.0; nseg = 4; nmc = 4000; Ts = T/nseg/5;
rng(1); pf = zeros(2, nmc);
for j = 1:nmc
    x = [0;0;0];
    for sgm = 1:nseg
        if rand < 0.7                                  % vértice del octaedro (entrada "bang-bang")
            Vtx = [vm 0 0; -vm 0 0; 0 vm 0; 0 -vm 0; 0 0 vm/Lg; 0 0 -vm/Lg]';
            nu = Vtx(:, randi(6));
        else                                           % punto aleatorio del borde
            d = randn(3,1); d(3) = d(3)*3;
            nu = escalar_en_poliedro(1e3*d, A, b);
        end
        for s = 1:5, x = x + Ts*[rotz2(x(3)+nu(3)*Ts/2)*nu(1:2); nu(3)]; end
    end
    pf(:,j) = x(1:2);
end
figure('Name','P07 Alcanzable en 1 s');
hold on; grid on; axis equal;
plot(pf(1,:), pf(2,:), '.', 'Color', [0.6 0.6 1], 'MarkerSize', 3);
plot(vm*T*[1 0 -1 0 1], vm*T*[0 1 0 -1 0], 'r', 'LineWidth', 1.5);
phi = linspace(0, 2*pi, 361); plot(vm*T*cos(phi), vm*T*sin(phi), 'k--');
% Estrategia "girar primero hasta el eje más cercano y luego ir en recta":
psi = abs(mod(phi + pi/4, pi/2) - pi/4);             % ángulo al eje x/y más cercano
dgir = max(0, vm*(T - psi/(vm/Lg)));
dsin = vm*T./(abs(cos(phi)) + abs(sin(phi)));
dbest = max(dgir, dsin);
plot(dbest.*cos(phi), dbest.*sin(phi), 'g', 'LineWidth', 1.5);
xlabel('X [m]'); ylabel('Y [m]'); title(sprintf('Posiciones alcanzables en %.0f s desde el reposo', T));
legend('Monte Carlo (girando)', 'sin girar: T \Omega_{xy}', 'cota |v| \leq v_{max}', 'girar y luego avanzar', 'location', 'best');
fprintf('Alcance en %.1f s: adelante %.2f m; en diagonal sin girar %.2f m;\n', T, vm*T, vm*T/sqrt(2));
fprintf('  en diagonal girando 45 grados primero: %.2f m (Monte Carlo: %.2f m)\n', ...
    vm*(T - (pi/4)/(vm/Lg)), max((pf(1,:)+pf(2,:))/sqrt(2)));
fprintf('  -> girar para orientar el eje "rápido" compensa a partir de T = %.2f s\n', ...
    ((pi/4)/(vm/Lg))/(1 - 1/sqrt(2)));
fprintf('     (el Monte Carlo sólo da una aproximación interior del conjunto).\n');

%% 2. Tubo de error con zonotopos
% Con K = diag(k, k, kth) (kx = ky), la dinámica del error en el MUNDO es
%       e_w' = -k e_w - R(th) d_xy,     e_th' = -kth e_th - d_th
% donde d = nu_real - nu_pedida es el error de ejecución de las ruedas. Si cada
% rueda se equivoca como mucho delta rad/s:  d = r J^+ delta  -> zonotopo D.
% R(th) D gira con el robot: se encierra en la caja de semilado rho_D (radio
% máximo de D en xy), que sí es invariante a la rotación.
k = 1.5; kth = 2; Ts = P.Ts;
delta = 0.5;                                       % rad/s por rueda (a priori)
D = zono([0;0;0], r*pinv(J)*delta*eye(4));
Vd = zono_vertices2d(D, [1 2]); rhoD = max(sqrt(sum(Vd.^2,1)));
[~, hiD] = zono_caja(D);
W = zono([0;0;0], Ts*diag([rhoD rhoD hiD(3)]));
Acl = diag([1-Ts*k, 1-Ts*k, 1-Ts*kth]);
E0 = zono([0;0;0], diag([0.05 0.05 5*pi/180]));   % incertidumbre inicial: 5 cm, 5 grados
Nk = 200; Rk = E0; lo = zeros(3,Nk); hi = lo;
for kk = 1:Nk
    [lo(:,kk), hi(:,kk)] = zono_caja(Rk);
    Rk = zono_reducir(zono_suma(zono_map(Acl, Rk), W), 10);
end
fprintf('\nTubo de error con delta = %.2f rad/s por rueda:\n', delta);
fprintf('  cota final |e_x|,|e_y| <= %.1f mm  (analítica rho_D/k = %.1f mm),  |e_th| <= %.2f grados\n', ...
    1e3*hi(1,end), 1e3*rhoD/k, 180/pi*hi(3,end));
% Monte Carlo para comprobar que el tubo contiene las trayectorias
nmc = 200; emc = zeros(3, Nk, nmc);
for j = 1:nmc
    e = E0.c + E0.G*(2*rand(3,1)-1);
    for kk = 1:Nk
        emc(:,kk,j) = e;
        e = Acl*e + W.G*sign(randn(3,1));           % perturbación en los vértices
    end
end
tk = (0:Nk-1)*Ts;
figure('Name','P07 Tubo de error');
subplot(1,2,1); hold on; grid on;
plot(tk, 1e3*squeeze(emc(1,:,1:30)), 'Color', [0.7 0.7 0.7]);
plot(tk, 1e3*hi(1,:), 'r', tk, 1e3*lo(1,:), 'r', 'LineWidth', 1.5);
xlabel('t [s]'); ylabel('e_x [mm]'); title('Tubo (zonotopos) y Monte Carlo');
subplot(1,2,2); hold on; grid on; axis equal;
zono_dibujar(Rk, [1 2], 'FaceColor', 'r');
plot(squeeze(emc(1,end,:)), squeeze(emc(2,end,:)), 'k.');
xlabel('e_x [m]'); ylabel('e_y [m]'); title('Conjunto final (aprox. invariante)');
fprintf('  Monte Carlo dentro del tubo: %.1f %%\n', 100*mean(all(all(emc <= hi + 1e-12 & emc >= lo - 1e-12, 1), 2)));

%% 3. Comprobación con el modelo completo (deslizamiento + motores distintos)
% Robot "real": cada motor con su Ke y su fricción identificados (dispersión).
Pr = P; Pr.mot.Ke = P.mot.Ke_i(:); Pr.mot.tc = P.mot.tc_i(:); Pr.mot.J = P.mot.J_i(:);
Cl = struct('K', diag([k k kth]), 'modo', 'presupuesto', 'A', A, 'b', b, 'rho', 0.8);
cfg = struct('modelo', 'deslizamiento', 'ctrl', 'lyapunov', 'Cl', Cl, 'sat_ruedas', 'escalado', ...
    'wmax_ref', wu, 'ref', @(t) trayectoria_ocho(t, 1.0, 25, 0.5), 'Tf', 25, 'realim', 'verdad', ...
    'PI', pi_rueda_diseno(P), 'Preal', Pr);
cfg.PI.aw = 'condicional';
Ls = sim_lazo_cerrado(P, cfg);
dn = Ls.nu - Ls.nu_cmd;                          % error de ejecución observado
dw = cin_inversa(dn, P);
fprintf('\nModelo completo: error de ejecución de rueda observado: p99 = %.2f rad/s, máx = %.2f rad/s\n', ...
    prctile_simple(abs(dw(:)), 99), max(abs(dw(:))));
ew = Ls.pref(1:2,:) - Ls.pose(1:2,:);
fprintf('  error de posición en régimen (t > 3 s): máx %.1f mm  (tubo con delta = %.2f: %.1f mm)\n', ...
    1e3*max(max(abs(ew(:, Ls.t > 3)))), delta, 1e3*hi(1,end));
figure('Name','P07 Modelo completo vs tubo'); hold on; grid on;
plot(Ls.t, 1e3*ew(1,:), 'b', Ls.t, 1e3*ew(2,:), 'c');
plot([3 Ls.t(end)], 1e3*hi(1,end)*[1 1], 'r--', [3 Ls.t(end)], -1e3*hi(1,end)*[1 1], 'r--');
xlabel('t [s]'); ylabel('error [mm]'); legend('e_X', 'e_Y', 'cota del tubo'); ylim([-1 1]*max(30, 1.5e3*hi(1,end)));
title('Error real con deslizamiento y motores distintos');

%% 4. Cuánto presupuesto necesita la realimentación (rho)
% Si el error vive en E (tubo), la realimentación K e vive en K*E. Para no
% saturar nunca hace falta  h_{K E}(A_i) <= (1 - rho) b_i  para cada cara i.
KE = zono_map(diag([k k kth]), Rk);
need = zeros(size(A,1),1);
for i = 1:size(A,1), need(i) = zono_soporte(KE, A(i,:)')/b(i); end
fprintf('\nRealimentación en régimen: necesita el %.1f %% del octaedro -> rho <= %.2f\n', 100*max(need), 1-max(need));
KE0 = zono_map(diag([k k kth]), E0);
need0 = max(arrayfun(@(i) zono_soporte(KE0, A(i,:)')/b(i), 1:size(A,1)));
fprintf('Con el error inicial E0 (5 cm, 5 grados) necesita el %.1f %% -> rho <= %.2f\n', 100*need0, 1-need0);
fprintf('Es lo mismo que hace un "tube MPC": endurecer b en h_{KE}(A_i) para que la\n');
fprintf('realimentación auxiliar siempre tenga sitio.\n');
