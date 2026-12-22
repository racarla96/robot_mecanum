%% P09 - Lyapunov, CLF y Control Barrier Functions (CBF)
% De la intuición a un controlador seguro para el robot real:
%   1) Estabilidad de Lyapunov: curvas de nivel, V decreciente y qué cambia al
%      muestrear a 40 Hz.
%   2) CLF-QP: pedir "V decrece" como RESTRICCIÓN de un QP que además respeta
%      el octaedro de saturación.
%   3) CBF: pedir "no salgo del conjunto seguro" como otra restricción. Esquivar
%      obstáculos con un filtro de seguridad.
%   4) Un límite de las CBF: los bloqueos (equilibrios no deseados).
%   5) Factibilidad: por qué aquí el QP siempre tiene solución, aun saturando.
%   6) Con el modelo completo (motores, deslizamiento): cuánto alfa admite la
%      frenada real y el margen que da el análisis de alcanzabilidad de p07.
% Ver el capítulo "Lyapunov y funciones barrera" del libro (modelado/matlab/GUIA.md).
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot(); Ts = P.Ts;
eta = 0.9; wu = eta*P.wmax;
[A, b] = limites_cuerpo(P, wu);
rrob = hypot(P.lx + 0.04, P.ly + 0.03);    % radio del círculo que envuelve al robot [m]
fprintf('Radio envolvente del robot: %.2f m\n\n', rrob);

%% 1. Estabilidad de Lyapunov con el error de seguimiento de p05
% e' = -k e - wz S e   (S antisimétrica: el giro del robot "rota" el error)
% V = |e|^2/2  ->  V' = -k |e|^2 = -2k V   ->  V(t) = V(0) exp(-2kt)
% Las trayectorias giran (espiral) pero SIEMPRE cruzan las curvas de nivel de V
% hacia dentro: eso es lo que garantiza V' < 0.
k = 1.5; wz = 2.0; S = [0 -1; 1 0];
figure('Name','P09 Lyapunov: curvas de nivel', 'Position', [50 50 1000 430]); subplot(1,2,1); hold on; grid on; axis equal;
phi = linspace(0, 2*pi, 200);
for rr = 0.1:0.1:0.5, plot(rr*cos(phi), rr*sin(phi), ':', 'Color', [0.6 0.6 0.6]); end
for e0 = [0.5 0; -0.3 0.4; 0.1 -0.45]'
    e = e0; E = e;
    for kk = 1:400, e = e + 0.005*(-k*e - wz*S*e); E(:,end+1) = e; end
    plot(E(1,:), E(2,:), 'LineWidth', 1.2); plot(e0(1), e0(2), 'ko');
end
xlabel('e_x [m]'); ylabel('e_y [m]'); title('Curvas de nivel de V y error');
% Tiempo discreto: e_{k+1} = (I - Ts K) e_k  ->  V_{k+1} = (1 - Ts k)^2 V_k
% Estable si |1 - Ts k| < 1, es decir 0 < Ts k < 2. Muestrear limita la ganancia.
subplot(1,2,2); hold on; grid on;
ks = [10 30 60 84];
for kk = ks
    Vk = 0.5*0.25*(1 - Ts*kk).^(2*(0:40));
    semilogy(0:40, Vk, 'o-', 'MarkerSize', 3);
end
set(gca, 'YScale', 'log', 'YTick', 10.^(-50:10:10)); ylim([1e-52 1e4]); xlabel('muestra k'); ylabel('V_k');
legend(arrayfun(@(x) sprintf('k T_s = %.2f', x*Ts), ks, 'UniformOutput', false), 'location', 'southwest');
title('A 40 Hz: estable sólo si k T_s < 2');
fprintf('Tiempo discreto: V decrece si 0 < k Ts < 2 -> k < %.0f 1/s a 40 Hz.\n', 2/Ts);
fprintf('  (p05 usa k = 1,5: k Ts = %.3f, lejísimos del límite)\n\n', 1.5*Ts);

%% 2. CLF-QP: estabilidad como restricción, con saturación
% Ir de (0,0,0) a (2, 1, 90 grados). Nominal: v = K e escalado al octaedro.
% CLF-QP: min |v|^2 + p d^2  s.a.  V' <= -gamma V + d,  A Rb' v <= b.
meta = [2; 1; pi/2];
Cq = struct('A', A, 'b', b, 'alfa', 1, 'obs', struct('c', {}, 'R', {}), 'rrob', rrob, 'margen', 0, ...
            'modo', 'clf', 'meta', meta, 'W', eye(3), 'gamma', 3, 'p_d', 1e4);
Sn = sim_cin_ctrl([0;0;0], @(x) ctrl_ir_a_meta(x, meta, 1.5*eye(3), A, b), 6, Ts);
Sq = sim_cin_ctrl([0;0;0], @(x) ctrl_clf_cbf(x, Cq), 6, Ts);
figure('Name','P09 CLF-QP', 'Position', [50 50 1000 400]);
subplot(1,3,1); hold on; grid on; axis equal;
plot(Sn.pose(1,:), Sn.pose(2,:), 'b', Sq.pose(1,:), Sq.pose(2,:), 'r');
for kk = [1 60 120 240], dibujar_robot(Sq.pose(:,kk), P, 'r'); end
plot(meta(1), meta(2), 'kx', 'MarkerSize', 12, 'LineWidth', 2);
axis([-0.3 2.4 -0.4 1.4]); legend('K e + escalado', 'CLF-QP', 'location', 'northwest'); title('Ir a la meta'); xlabel('X [m]'); ylabel('Y [m]');
subplot(1,3,2); semilogy(Sn.t, Sn.V, 'b', Sq.t, Sq.V, 'r'); grid on; xlabel('t [s]'); ylabel('V'); title('V(t)');
subplot(1,3,3); plot(Sq.t, Sq.d, 'r'); grid on; xlabel('t [s]'); ylabel('holgura d'); title('Cuándo se relaja la CLF');
t_umbral = @(S) min([S.t(find(S.V < 1e-3, 1)), NaN]);
fprintf('Ir a la meta: V < 1e-3 en %.2f s (nominal) y %.2f s (CLF-QP)\n', t_umbral(Sn), t_umbral(Sq));
fprintf('  Holgura d > 0 durante %.2f s: mientras la saturación impide decrecer a ritmo gamma.\n', ...
    Ts*sum(Sq.d > 0.05*3*Sq.V));
fprintf('  Fuera de saturación el CLF-QP da la v de MÍNIMA norma que cumple V'' = -gamma V.\n\n');

%% 3. CBF: esquivar obstáculos con un filtro de seguridad
% Obstáculos circulares; el robot se modela como un círculo de radio rrob.
% h_i = |p - c_i|^2 - (R_i + rrob + margen)^2 >= 0  es el conjunto seguro.
% Condición CBF: h_i' >= -alfa h_i. Con h_i grande el robot va libre; cerca del
% borde sólo se permite acercarse cada vez más despacio (h decae como mucho
% exponencialmente y NUNCA cruza el cero).
obs = struct('c', {[1.1; 0.15], [2.0; -0.35]}, 'R', {0.20, 0.15});
meta = [3.0; 0; 0];
nominal = @(x) ctrl_ir_a_meta(x, meta, 1.5*eye(3), A, b);
alfas = [0.5 2 8];
figure('Name','P09 CBF: obstáculos', 'Position', [50 50 1100 420]);
subplot(1,2,1); hold on; grid on; axis equal;
for i = 1:numel(obs)
    patch(obs(i).c(1) + obs(i).R*cos(phi), obs(i).c(2) + obs(i).R*sin(phi), [0.5 0.5 0.5]);
    plot(obs(i).c(1) + (obs(i).R + rrob)*cos(phi), obs(i).c(2) + (obs(i).R + rrob)*sin(phi), 'k:');
end
Sx = sim_cin_ctrl([0;0;0], nominal, 5, Ts);
plot(Sx.pose(1,:), Sx.pose(2,:), 'k--'); hl = zeros(1,4);
col = {'b', 'm', 'r'}; Sc = cell(1,3);
leg = {'sin filtro'};
for j = 1:3
    Cf = struct('A', A, 'b', b, 'alfa', alfas(j), 'obs', obs, 'rrob', rrob, 'margen', 0.02, 'modo', 'filtro');
    Sc{j} = sim_cin_ctrl([0;0;0], @(x) filtro_cbf(x, nominal, Cf), 8, Ts);
    plot(Sc{j}.pose(1,:), Sc{j}.pose(2,:), col{j}, 'LineWidth', 1.2);
    leg{end+1} = sprintf('CBF \\alpha = %g', alfas(j));
end
for kk = 1:40:size(Sc{2}.pose,2), dibujar_robot(Sc{2}.pose(:,kk), P, 'm'); end
plot(meta(1), meta(2), 'kx', 'MarkerSize', 12, 'LineWidth', 2);
axis([-0.2 3.2 -0.8 0.7]); xlabel('X [m]'); ylabel('Y [m]'); title('Filtro CBF (punteado: borde para el centro)');
subplot(1,2,2); hold on; grid on;
dist = @(Sv) min(cell2mat(arrayfun(@(i) sqrt(sum((Sv.pose(1:2,:) - obs(i).c).^2,1)) - obs(i).R - rrob, ...
              (1:numel(obs))', 'UniformOutput', false)), [], 1);
hl(1) = plot(Sx.t, 1e3*dist(Sx), 'k--');
for j = 1:3, hl(j+1) = plot(Sc{j}.t, 1e3*dist(Sc{j}), col{j}); end
plot([0 8], [0 0], 'k'); ylim([-150 400]);
xlabel('t [s]'); ylabel('holgura al obstáculo [mm]'); legend(hl, leg, 'location', 'northeast');
title('Holgura (negativa = choque)');
fprintf('Obstáculos: holgura mínima sin filtro %.0f mm (CHOCA)\n', 1e3*min(dist(Sx)));
for j = 1:3
    tl = Sc{j}.t(find(sqrt(sum((Sc{j}.pose(1:2,:) - meta(1:2)).^2,1)) < 0.02, 1));
    if isempty(tl), tl = NaN; end
    fprintf('  alfa = %3.1f: holgura mínima %5.1f mm, llega a la meta en %.1f s\n', alfas(j), 1e3*min(dist(Sc{j})), tl);
end
fprintf('  alfa pequeño = conservador (frena pronto, rodea lejos); alfa grande = apura.\n\n');

%% 4. Bloqueo: la CBF puede crear equilibrios no deseados
% Meta justo detrás de un obstáculo, en línea: el nominal empuja hacia el
% obstáculo y la CBF lo frena con la misma dirección -> v = 0 sin llegar.
obs1 = struct('c', {[1.2; 0]}, 'R', {0.2}); meta = [2.6; 0; 0];
Cf = struct('A', A, 'b', b, 'alfa', 2, 'obs', obs1, 'rrob', rrob, 'margen', 0.02, 'modo', 'filtro');
nominal = @(x) ctrl_ir_a_meta(x, meta, 1.5*eye(3), A, b);
Sd = sim_cin_ctrl([0;0;0], @(x) filtro_cbf(x, nominal, Cf), 8, Ts);
% Remedio sencillo: un pequeño término tangencial en el nominal cerca del obstáculo
nominal2 = @(x) nominal_con_rodeo(x, nominal, obs1, rrob, 0.4);
Sr = sim_cin_ctrl([0;0;0], @(x) filtro_cbf(x, nominal2, Cf), 8, Ts);
figure('Name','P09 Bloqueo'); hold on; grid on; axis equal;
patch(obs1.c(1) + obs1.R*cos(phi), obs1.c(2) + obs1.R*sin(phi), [0.5 0.5 0.5]);
plot(obs1.c(1) + (obs1.R + rrob)*cos(phi), obs1.c(2) + (obs1.R + rrob)*sin(phi), 'k:');
plot(Sd.pose(1,:), Sd.pose(2,:), 'r', 'LineWidth', 1.5); plot(Sr.pose(1,:), Sr.pose(2,:), 'b', 'LineWidth', 1.2);
plot(meta(1), meta(2), 'kx', 'MarkerSize', 12, 'LineWidth', 2);
legend('obstáculo', 'borde para el centro', 'CBF: se queda bloqueado', 'CBF + término tangencial', 'location', 'best');
xlabel('X [m]'); ylabel('Y [m]'); title('Equilibrio no deseado y cómo romperlo');
fprintf('Bloqueo: el robot se para a %.2f m de la meta. Con término tangencial llega a %.3f m.\n', ...
    norm(Sd.pose(1:2,end) - meta(1:2)), norm(Sr.pose(1:2,end) - meta(1:2)));
fprintf('  Las CBF garantizan SEGURIDAD, no llegar: eso es tarea del planificador.\n\n');

%% 5. Factibilidad con saturación
% El robot visto en el mundo es un integrador (p' = v) y v = 0 cumple:
%   - el octaedro (A*0 = 0 <= b),
%   - cada CBF si h_i >= 0  (0 >= -alfa h_i).
% Luego el QP del filtro SIEMPRE es factible: la saturación nunca rompe la
% seguridad. Con la CLF dentro, se usa la holgura d para que tampoco falle.
% Esto deja de ser cierto si el robot no puede parar al instante (inercia,
% límite de aceleración): entonces h tiene grado relativo 2 y hacen falta
% CBF de orden superior o descontar la distancia de frenado.
fprintf('Factibilidad: v = 0 siempre cumple octaedro y CBF -> el QP no falla nunca\n');
fprintf('  (mientras se pueda parar al instante; ver sección 6).\n\n');

%% 6. Modelo completo: motores, PI, deslizamiento y margen de seguridad
% La CBF supone que el robot hace exactamente la v pedida. En realidad las
% ruedas tardan (~35 ms con el PI 2GDL, más con el del firmware), deslizan y
% el control va a 40 Hz. El error de ejecución está acotado por el tubo de p07
% (unos 17 mm con delta = 0,5 rad/s por rueda): ese es el MARGEN que hay que
% sumar al radio para que la garantía valga en el robot real.
obs = struct('c', {[1.1; 0.15], [2.0; -0.35]}, 'R', {0.20, 0.15}); meta = [3.0; 0; 0];
Pr = P; Pr.mot.Ke = P.mot.Ke_i(:); Pr.mot.tc = P.mot.tc_i(:); Pr.mot.J = P.mot.J_i(:);
PI = pi_rueda_diseno(P); PI.limI = true; PI.Imax = P.mot.Ipk;
nominal = @(x) ctrl_ir_a_meta(x, meta, 1.5*eye(3), A, b);
casos = {'alfa = 8, sin margen', 8, 0; 'alfa = 8, margen 17 mm (tubo p07)', 8, 0.017; ...
         'alfa = 2, sin margen', 2, 0; 'alfa = 2, margen 17 mm (tubo p07)', 2, 0.017};
figure('Name','P09 Modelo completo'); hold on; grid on;
for j = 1:size(casos,1)
    Cf = struct('A', A, 'b', b, 'alfa', casos{j,2}, 'obs', obs, 'rrob', rrob, 'margen', casos{j,3}, 'modo', 'filtro');
    cfg = struct('modelo', 'deslizamiento', 'ctrl', 'funcion', 'fn', @(x, t) filtro_cbf(x, nominal, Cf), ...
                 'sat_ruedas', 'escalado', 'wmax_ref', wu, 'PI', PI, 'Preal', Pr, 'realim', 'verdad', ...
                 'ref', @(t) struct('p', zeros(3,1), 'dp', zeros(3,1)), 'Tf', 6, 'pose0', [0;0;0]);
    Lc = sim_lazo_cerrado(P, cfg);
    Sv.pose = Lc.pose; dmin = dist(Sv);
    plot(Lc.t, 1e3*dmin);
    fprintf('Modelo completo, %-36s holgura mínima %5.1f mm\n', casos{j,1}, 1e3*min(dmin));
end
plot([0 6], [0 0], 'k'); ylim([-80 200]); xlabel('t [s]'); ylabel('holgura al obstáculo [mm]');
legend(casos(:,1), 'location', 'best'); title('CBF con el modelo completo (motores + deslizamiento)');
% Por qué alfa = 8 choca aunque haya margen: la CBF cinemática permite acercarse
% a velocidad alfa*delta (delta = holgura). A plena velocidad v el robot sólo
% empieza a frenar cuando delta ~ v/alfa y debe hacerlo con deceleración ~ alfa*v.
% Las ruedas no dan más de a_max ~ mu*g (deslizan) ni más del par de los motores:
% la condición práctica es  alfa <= a_max / v_max.
amax = P.cont.mu*9.81; vmx = P.r*wu;
fprintf('Frenada: a_max ~ mu g = %.1f m/s^2, v_max = %.2f m/s -> alfa <= %.1f 1/s\n', amax, vmx, amax/vmx);
fprintf('  Con alfa mayor la CBF pide frenadas imposibles: el margen de seguimiento (tubo de p07)\n');
fprintf('  no basta, porque el error ya no es pequeño. Con alfa pequeño el margen sí cubre el\n');
fprintf('  retraso de las ruedas. Alternativa rigurosa: CBF de orden superior con la aceleración.\n');
