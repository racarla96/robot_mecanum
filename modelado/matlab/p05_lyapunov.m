%% P05 - Seguimiento de trayectoria con Lyapunov y saturación
% Robot holónomo, error expresado en ejes del robot:
%       e = R(th)'(p_r - p),   e_th = th_r - th
% Ley de control (ctrl_lyapunov.m):  nu = ff + K [e; e_th],  ff = [R(th)' dp_r; dth_r]
% Dinámica del error con nu aplicado exactamente:
%       e'    = -wz S e - K_xy e,   S = [0 -1; 1 0]
%       e_th' = -k_th e_th
% Con V = 1/2 (|e|^2 + e_th^2):   V' = -[e;e_th]' K [e;e_th]   (e'Se = 0)
%   -> convergencia exponencial global... SI NO HAY SATURACIÓN.
%
% Con saturación (octaedro Omega de p02) se comparan:
%   A) ingenuo + recorte de ruedas      (lo que pasa si no se piensa en ello)
%   B) ingenuo + escalado de ruedas     (conserva la dirección de nu)
%   C) presupuesto rho:  ff en rho*Omega, fb en (1-rho)*Omega, ambos escalados
%      conservando la dirección -> nunca satura y V' = -alfa(e) e'Ke < 0
%   D) C + escalado temporal: si ff no cabe, se ralentiza el reloj de la
%      referencia (tau' = alfa_ff). Se recorre el MISMO camino más despacio y
%      la demostración de Lyapunov vale tal cual en el tiempo tau.
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot();
eta = 0.9; wu = eta*P.wmax;
[A, b] = limites_cuerpo(P, wu);

%% 1. ¿Cabe la referencia en el octaedro?
t = 0:P.Ts:40;
for Tper = [25 8]
    R = trayectoria_ocho(t, 1.0, Tper, 0.5);
    uso = max(max(A*R.nu, [], 1)./b(1));
    fprintf('Ocho de periodo %2d s: la referencia usa el %3.0f %% del octaedro\n', Tper, 100*uso);
end
fprintf('  -> con periodo 8 s la trayectoria es IMPOSIBLE para el robot.\n\n');

%% 2. Trayectoria factible, arranque desplazado: la prueba de Lyapunov en acción
ref = @(t) trayectoria_ocho(t, 1.0, 25, 0.5);
Cl  = struct('K', diag([1.5 1.5 2]), 'modo', 'presupuesto', 'A', A, 'b', b, 'rho', 0.8);
cfg = struct('modelo', 'cinematico', 'ctrl', 'lyapunov', 'Cl', Cl, 'sat_ruedas', 'escalado', ...
             'wmax_ref', wu, 'ref', ref, 'Tf', 25, 'realim', 'verdad', 'pose0', [-0.4; 0.3; -0.8]);
L0 = sim_lazo_cerrado(P, cfg);
dV = diff(L0.V);
trans = L0.V(1:end-1) > 1e-5;     % mientras el error es apreciable
fprintf('Trayectoria factible: durante el transitorio (V > 1e-5) V decrece en el %.0f %% de los pasos\n', ...
    100*mean(dV(trans) < 0));
fprintf('  Error residual: %.2f mm (control muestreado a 40 Hz: e_{k+1} ~ (I - Ts K) e_k + O(Ts^2))\n', ...
    1e3*max(sqrt(sum(L0.e(1:2, L0.t > 10).^2, 1))));
fprintf('  rho = %.2f: el %.0f %% del octaedro para la referencia y el resto para corregir.\n', Cl.rho, 100*Cl.rho);
figure('Name','P05 Lyapunov, trayectoria factible');
subplot(1,2,1); hold on; grid on; axis equal;
plot(L0.pref(1,:), L0.pref(2,:), 'k--'); plot(L0.pose(1,:), L0.pose(2,:), 'b');
for k = 1:80:numel(L0.t), dibujar_robot(L0.pose(:,k), P, 'b'); end
xlabel('X [m]'); ylabel('Y [m]'); title('Ocho de 25 s, arranque desplazado');
subplot(1,2,2); semilogy(L0.t, L0.V); grid on; xlabel('t [s]'); ylabel('V = |e|^2/2');
title('V(t) decrece hasta el error residual');

%% 3. Trayectoria imposible (periodo 8 s): cuatro formas de saturar
ref = @(t) trayectoria_ocho(t, 1.0, 8, 0.5);
cfg.ref = ref; cfg.Tf = 16; cfg.pose0 = [0; 0; 0];
casos = {'A) ingenuo + recorte', 'ingenuo', 'recorte', false;
         'B) ingenuo + escalado', 'ingenuo', 'escalado', false;
         'C) presupuesto', 'presupuesto', 'escalado', false;
         'D) presupuesto + escalado temporal', 'presupuesto', 'escalado', true};
col = {'r', 'm', 'b', 'g'};
figure('Name','P05 Saturación');
Ls = cell(1,4);
for c = 1:4
    cfg.Cl.modo = casos{c,2}; cfg.sat_ruedas = casos{c,3}; cfg.escalado_tiempo = casos{c,4};
    Ls{c} = sim_lazo_cerrado(P, cfg); Lc = Ls{c};
    % error respecto al CAMINO (distancia al punto más cercano del ocho), no al tiempo
    Rg = trayectoria_ocho(linspace(0, 8, 2000), 1.0, 8, 0.5);
    dcam = zeros(1, numel(Lc.t));
    for k = 1:numel(Lc.t), dcam(k) = min(sqrt(sum((Rg.p(1:2,:) - Lc.pose(1:2,k)).^2, 1))); end
    subplot(2,2,1); hold on; plot(Lc.pose(1,:), Lc.pose(2,:), col{c});
    subplot(2,2,2); hold on; plot(Lc.t, 1e3*dcam, col{c});
    subplot(2,2,3); hold on; plot(Lc.t, max(abs(Lc.w_ref), [], 1), col{c});
    subplot(2,2,4); hold on; plot(Lc.t, Lc.tau, col{c});
    fprintf('%-36s error al camino: medio %5.1f mm, máx %5.1f mm; vueltas completadas %.2f\n', ...
        casos{c,1}, 1e3*mean(dcam(Lc.t > 2)), 1e3*max(dcam(Lc.t > 2)), Lc.tau(end)/8);
end
subplot(2,2,1); plot(Rg.p(1,:), Rg.p(2,:), 'k--'); axis equal; grid on; title('Camino'); xlabel('X [m]'); ylabel('Y [m]');
subplot(2,2,2); grid on; ylabel('distancia al camino [mm]'); xlabel('t [s]');
subplot(2,2,3); plot([0 cfg.Tf], [wu wu], 'k--'); grid on; ylabel('max |\omega_{ref}| [rad/s]'); xlabel('t [s]');
subplot(2,2,4); plot([0 cfg.Tf], [0 cfg.Tf], 'k--'); grid on; ylabel('reloj de la referencia \tau [s]'); xlabel('t [s]');
legend(casos(:,1), 'location', 'northwest');
fprintf('\nConclusión: con la referencia imposible, A y B se salen del camino (B al menos\n');
fprintf('sin torcer la dirección); C se queda atrás pero la demostración sigue valiendo;\n');
fprintf('D recorre exactamente el ocho, sólo que más despacio (escalado temporal).\n');
