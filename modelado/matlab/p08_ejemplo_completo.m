%% P08 - Ejemplo real de punta a punta
% Todo junto, con los parámetros reales y los efectos que hay en el robot:
%   - motores con su Ke y su fricción identificados (dispersión entre los 4),
%   - modelo dinámico con deslizamiento de rodillos (mu = 0,3),
%   - PI de rueda a 40 Hz con antiwindup, PWM de 12 bits y bus de 12 V,
%   - encoders de 4480 cuentas/vuelta y odometría por cinemática directa,
%   - controlador de trayectoria: Lyapunov con presupuesto (+ escalado temporal) o MPC.
% Se compara además realimentar con la pose VERDADERA (como si hubiera un
% sistema de captura de movimiento) o con la ODOMETRÍA (lo que hay hoy).
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P  = params_robot();
Pr = P; Pr.mot.Ke = P.mot.Ke_i(:); Pr.mot.tc = P.mot.tc_i(:); Pr.mot.J = P.mot.J_i(:);   % robot "real"
eta = 0.9; wu = eta*P.wmax;
[A, b] = limites_cuerpo(P, wu);
PI = pi_rueda_diseno(P); PI.aw = 'condicional'; PI.limI = true; PI.Imax = P.mot.Ipk;

Cl = struct('K', diag([1.5 1.5 2]), 'modo', 'presupuesto', 'A', A, 'b', b, 'rho', 0.8);
Cm = struct('N', 20, 'Tm', 0.05, 'Q', diag([20 20 5]), 'Qf', diag([50 50 10]), ...
            'R', 0.05*eye(3), 'S', 0.5*eye(3), 'A', A, 'b', b, 'amax', [1.5; 1.5; 8]);
base = struct('modelo', 'deslizamiento', 'sat_ruedas', 'escalado', 'wmax_ref', wu, ...
              'PI', PI, 'Preal', Pr, 'Cl', Cl, 'Cm', Cm, 'mpc_div', 2, 'pose0', [0;0;0]);

Tper = 12;                 % ocho de 12 s: usa ~150 % del octaedro -> satura
ref  = @(t) trayectoria_ocho(t, 1.0, Tper, 0.5);
Rg   = trayectoria_ocho(linspace(0, Tper, 2000), 1.0, Tper, 0.5);
uso  = max(max(A*trayectoria_ocho(0:0.01:Tper, 1.0, Tper, 0.5).nu, [], 1)./b(1));
fprintf('Ocho de %d s: la referencia usa el %.0f %% del octaedro usable.\n\n', Tper, 100*uso);

casos = {'Lyapunov + esc. temporal (pose verdadera)', 'lyapunov', true,  'verdad',    'Lyapunov, pose real';
         'Lyapunov + esc. temporal (odometría)',      'lyapunov', true,  'odometria', 'Lyapunov, odometría';
         'MPC (pose verdadera)',                       'mpc',      false, 'verdad',    'MPC, pose real';
         'MPC (odometría)',                            'mpc',      false, 'odometria', 'MPC, odometría'};
nc = size(casos,1); Ls = cell(1,nc);
for c = 1:nc
    cfg = base; cfg.ctrl = casos{c,2}; cfg.escalado_tiempo = casos{c,3}; cfg.realim = casos{c,4};
    cfg.ref = ref; cfg.Tf = 2*Tper;
    Ls{c} = sim_lazo_cerrado(P, cfg);
end

%% Métricas
fprintf('%-44s %8s %8s %8s %7s %7s %7s %8s\n', 'caso', 'e_cam', 'e_cam', 'deriva', 'max w', 'max i', 't>1,2A', 'energía');
fprintf('%-44s %8s %8s %8s %7s %7s %7s %8s\n', '', 'med[mm]', 'máx[mm]', 'odo[mm]', '[rad/s]', '[A]', '[%]', '[J]');
for c = 1:nc
    L = Ls{c};
    dcam = arrayfun(@(k) min(sqrt(sum((Rg.p(1:2,:) - L.pose(1:2,k)).^2,1))), 1:numel(L.t));
    der  = sqrt(sum((L.pose(1:2,end) - L.pose_odo(1:2,end)).^2));
    E    = sum(P.Vbus*max(L.ibat, 0))*P.Ts;
    sel = L.t > 2;
    fprintf('%-44s %8.1f %8.1f %8.1f %7.1f %7.2f %7.1f %8.0f\n', casos{c,1}, 1e3*mean(dcam(sel)), ...
        1e3*max(dcam(sel)), 1e3*der, max(abs(L.w(:))), max(abs(L.i(:))), ...
        100*mean(any(abs(L.i) > P.mot.Imax, 1)), E);
end
fprintf('\ne_cam: distancia de la pose VERDADERA al camino; deriva odo: |pose verdadera - odometría| al final.\n');
fprintf('Con realimentación por odometría el controlador sigue muy bien... a la odometría:\n');
fprintf('el deslizamiento hace que la pose verdadera derive y nadie lo ve. Hace falta\n');
fprintf('una medida independiente (IMU para th, balizas/LiDAR para X,Y) y un filtro de\n');
fprintf('Kalman: ver docs/modelo_y_estimacion.md, sección 4.\n');

%% Figuras
col = {'b', 'c', 'r', 'm'};
figure('Name','P08 Trayectorias');
for c = 1:nc
    subplot(2,2,c); hold on; grid on; axis equal;
    plot(Rg.p(1,:), Rg.p(2,:), 'k--'); plot(Ls{c}.pose(1,:), Ls{c}.pose(2,:), col{c});
    plot(Ls{c}.pose_odo(1,:), Ls{c}.pose_odo(2,:), ':', 'Color', [0.4 0.4 0.4]);
    title(casos{c,5}); if c == 1, legend('camino', 'verdadera', 'odometría', 'location', 'best'); end
end
L = Ls{1};
figure('Name','P08 Señales (Lyapunov, pose verdadera)');
subplot(4,1,1); plot(L.t, L.w); hold on; plot(L.t([1 end]), P.wmax*[1 1], 'k--', L.t([1 end]), -P.wmax*[1 1], 'k--');
grid on; ylabel('\omega [rad/s]'); legend('FL','FR','RL','RR','location','eastoutside'); title('Ruedas');
subplot(4,1,2); plot(L.t, L.u); grid on; ylabel('u [V]');
subplot(4,1,3); plot(L.t, L.i); hold on; plot(L.t([1 end]), P.mot.Imax*[1 1], 'k--', L.t([1 end]), -P.mot.Imax*[1 1], 'k--');
grid on; ylabel('i [A]');
subplot(4,1,4); plot(L.t, 1e3*L.desl); grid on; ylabel('desliz. [mm/s]'); xlabel('t [s]');
ylim([-60 60]);   % el pico inicial (arranque con la referencia ya en marcha) se sale de escala
figure('Name','P08 Error y reloj');
subplot(2,1,1); hold on; grid on;
for c = [1 3], plot(Ls{c}.t, 1e3*sqrt(sum(Ls{c}.e(1:2,:).^2,1)), col{c}); end
ylabel('|e_{xy}| [mm]'); legend(casos{[1 3],5}); title('Error respecto a la referencia en el tiempo');
subplot(2,1,2); hold on; grid on; plot(Ls{1}.t, Ls{1}.tau, 'b'); plot(Ls{1}.t([1 end]), Ls{1}.t([1 end]), 'k--');
xlabel('t [s]'); ylabel('\tau [s]'); title('Reloj de la referencia (Lyapunov): se ralentiza donde no cabe');
