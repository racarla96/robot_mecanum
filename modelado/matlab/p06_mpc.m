%% P06 - Control predictivo (MPC) con las restricciones reales de saturación
% Modelo de predicción (ctrl_mpc.m): la pose en el mundo con entrada v = velocidad
% en el mundo, z_{k+1} = z_k + Tm v_k. Lineal y exacto para un robot holónomo.
% Las restricciones son las que de verdad limitan el robot:
%   - Velocidad de ruedas (octaedro de p02):  A Rb(th_k)' v_k <= b
%     (Rb depende de la orientación -> se evalúa con la de la referencia: LTV)
%   - Aceleración (límite de corriente/tracción de p02): |v_k - v_{k-1}| <= amax Tm
% Coste: error de seguimiento + esfuerzo respecto a la referencia + variación.
% Se resuelve un QP (quadprog) cada Tm = 50 ms con horizonte N = 20 (1 s).
%
% Diferencias con el Lyapunov de p05:
%   + el MPC VE la curva que viene y reparte el error de forma óptima;
%   + las restricciones de aceleración entran de forma natural;
%   - no hay una demostración de estabilidad tan sencilla (haría falta coste y
%     conjunto terminales, ver p07) y cuesta resolver un QP en tiempo real
%     (en el PC/ROS 2, no en el Arduino).
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot();
eta = 0.9; wu = eta*P.wmax;
[A, b] = limites_cuerpo(P, wu);

Cm = struct('N', 20, 'Tm', 0.05, 'Q', diag([20 20 5]), 'Qf', diag([50 50 10]), ...
            'R', 0.05*eye(3), 'S', 0.5*eye(3), 'A', A, 'b', b, 'amax', [1.5; 1.5; 8]);
Cl = struct('K', diag([1.5 1.5 2]), 'modo', 'presupuesto', 'A', A, 'b', b, 'rho', 0.8);
base = struct('modelo', 'cinematico', 'sat_ruedas', 'escalado', 'wmax_ref', wu, ...
              'realim', 'verdad', 'mpc_div', 2, 'Cl', Cl, 'Cm', Cm);

%% 1. Trayectoria factible con arranque desplazado
cfg = base; cfg.ref = @(t) trayectoria_ocho(t, 1.0, 25, 0.5); cfg.Tf = 12;
cfg.pose0 = [-0.4; 0.3; -0.8];
cfg.ctrl = 'mpc';      tic; Lm = sim_lazo_cerrado(P, cfg); tm = toc;
cfg.ctrl = 'lyapunov'; Ll = sim_lazo_cerrado(P, cfg);
fprintf('Tiempo medio por QP: %.1f ms (Tm = %.0f ms)\n', 1e3*tm/(numel(Lm.t)/cfg.mpc_div), 1e3*Cm.Tm);
figure('Name','P06 MPC vs Lyapunov (arranque)');
subplot(1,3,1); hold on; grid on; axis equal;
plot(Lm.pref(1,:), Lm.pref(2,:), 'k--'); plot(Lm.pose(1,:), Lm.pose(2,:), 'r'); plot(Ll.pose(1,:), Ll.pose(2,:), 'b');
legend('referencia', 'MPC', 'Lyapunov', 'location', 'southoutside'); title('Arranque desplazado');
subplot(1,3,2); hold on; grid on;
plot(Lm.t, sqrt(sum(Lm.e(1:2,:).^2,1)), 'r'); plot(Ll.t, sqrt(sum(Ll.e(1:2,:).^2,1)), 'b');
xlabel('t [s]'); ylabel('|e_{xy}| [m]'); title('Error de posición');
subplot(1,3,3); hold on; grid on;
% aceleración en el MUNDO por eje, medida cada Tm (el MPC cambia la orden cada Tm)
vw = @(L) [cos(L.pose(3,:)).*L.nu(1,:) - sin(L.pose(3,:)).*L.nu(2,:);
           sin(L.pose(3,:)).*L.nu(1,:) + cos(L.pose(3,:)).*L.nu(2,:)];
idx = 1:cfg.mpc_div:numel(Lm.t);
vm = vw(Lm); am = diff(vm(:,idx), 1, 2)/Cm.Tm;
vl = vw(Ll); al = diff(vl(:,idx), 1, 2)/Cm.Tm;
plot(Lm.t(idx(2:end)), max(abs(am),[],1), 'r'); plot(Ll.t(idx(2:end)), max(abs(al),[],1), 'b');
plot([0 cfg.Tf], Cm.amax(1)*[1 1], 'k--');
xlabel('t [s]'); ylabel('max_{x,y} |a| [m/s^2]'); title('Aceleración (mundo)');
fprintf('Aceleración máx. por eje: MPC %.2f m/s^2 (límite %.1f), Lyapunov %.2f m/s^2 (sin límite explícito)\n', ...
    max(abs(am(:))), Cm.amax(1), max(abs(al(:))));

%% 2. Trayectoria imposible (periodo 8 s)
cfg = base; cfg.ref = @(t) trayectoria_ocho(t, 1.0, 8, 0.5); cfg.Tf = 16; cfg.pose0 = [0;0;0];
cfg.ctrl = 'mpc'; Lm2 = sim_lazo_cerrado(P, cfg);
cfg.ctrl = 'lyapunov'; cfg.escalado_tiempo = true; Ll2 = sim_lazo_cerrado(P, cfg);
Rg = trayectoria_ocho(linspace(0, 8, 2000), 1.0, 8, 0.5);
figure('Name','P06 MPC con referencia imposible');
subplot(1,2,1); hold on; grid on; axis equal;
plot(Rg.p(1,:), Rg.p(2,:), 'k--'); plot(Lm2.pose(1,:), Lm2.pose(2,:), 'r'); plot(Ll2.pose(1,:), Ll2.pose(2,:), 'g');
legend('camino', 'MPC', 'Lyapunov + escalado temporal', 'location', 'southoutside');
title('Ocho imposible (periodo 8 s)');
subplot(1,2,2); hold on; grid on;
plot(Lm2.t, max(abs(Lm2.w_ref),[],1), 'r'); plot(Ll2.t, max(abs(Ll2.w_ref),[],1), 'g'); plot([0 16], [wu wu], 'k--');
xlabel('t [s]'); ylabel('max |\omega_{ref}| [rad/s]'); title('El MPC usa el octaedro hasta el borde');
dc = @(L) arrayfun(@(k) min(sqrt(sum((Rg.p(1:2,:) - L.pose(1:2,k)).^2,1))), 1:numel(L.t));
d1 = dc(Lm2); d2 = dc(Ll2);
fprintf('Ocho imposible: MPC   error al camino medio %.0f mm, máx %.0f mm, va al ritmo de la referencia\n', 1e3*mean(d1(Lm2.t>2)), 1e3*max(d1(Lm2.t>2)));
fprintf('                Lyap.+escalado temporal: medio %.1f mm, recorre %.2f vueltas en 16 s (de 2)\n', 1e3*mean(d2(Ll2.t>2)), Ll2.tau(end)/8);
fprintf('El MPC "recorta" el ocho para no quedarse atrás en el tiempo: es lo óptimo\n');
fprintf('para SU coste (error en el tiempo). Si importa el camino, el coste debe\n');
fprintf('penalizar el error geométrico o liberar el tiempo (MPC de seguimiento de camino).\n');
