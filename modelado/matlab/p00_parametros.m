%% P00 - Parámetros reales del robot y modelo del motor
% Robot mecanum Nexus 4WD con 4 motores Pololu 37D 70:1 (12 V, encoder 64 CPR),
% Arduino Due + Adafruit Motor Shield V2 (TB6612) y bus de 12 V regulado.
%
% Este script:
%   1) muestra los parámetros de params_robot.m,
%   2) comprueba el modelo del motor contra la hoja de datos (punto de vacío,
%      punto de bloqueo) y
%   3) si encuentra los ensayos de identificación, compara simulación y medida.
%
% Modelo del motor (referido al eje de salida, tras la reductora 70:1):
%
%     Lm di/dt = u - R i - Ke w
%     J  dw/dt = Kt i - tc sign(w) - b w - tau_carga
%
% Sobre la identificación (ver la cabecera de params_robot.m):
%  - El INA219 mide la corriente de la BATERÍA. Con PWM, i_bat = duty * i_motor.
%    Si no se tiene en cuenta, la corriente "medida" a baja tensión parece
%    mucho menor que la real y el ajuste da parámetros incoherentes
%    (p. ej. 3,4 A en vacío con los valores antiguos de s_parametros.m).
%  - Con la rueda en el aire sólo se identifica Kt/J (y tc/J, b/J), no cada uno
%    por separado. Kt se fija con la hoja de datos: 2,65 N·m / 5,2 A = 0,51.
%  - Kt (0,51) < Ke (0,69): en el eje de salida la diferencia es el rendimiento
%    de la reductora, eta ~ Kt/Ke ~ 0,74.
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot();
M = P.mot;

fprintf('--- Geometría ---\n r = %.3f m, lx = %.3f m, ly = %.4f m, lx+ly = %.4f m\n', P.r, P.lx, P.ly, P.L);
fprintf(' m = %.2f kg, Iz = %.3f kg m^2 (A MEDIR)\n', P.m, P.Iz);
fprintf('--- Motor (eje de salida) ---\n R=%.2f Ohm  Lm=%.1f mH  Kt=%.2f N m/A  Ke=%.2f V s/rad\n', M.R, 1e3*M.Lm, M.Kt, M.Ke);
fprintf(' J=%.4f kg m^2  tc=%.3f N m  b=%.1e N m s\n', M.J, M.tc, M.b);
fprintf(' Constante de tiempo mecánica  J R/(Kt Ke) = %.0f ms\n', 1e3*M.J*M.R/(M.Kt*M.Ke));
fprintf(' Constante de tiempo eléctrica Lm/R        = %.1f ms  (<< mecánica)\n', 1e3*M.Lm/M.R);

%% 1. Comprobación con la hoja de datos (12 V)
w0 = (12 - M.R*M.tc/M.Kt)/M.Ke;  i0 = M.tc/M.Kt;
ist = 12/M.R; tst = M.Kt*ist - M.tc;
fprintf('\n             modelo     hoja de datos\n');
fprintf(' w vacío    %5.1f      15,7 rad/s (150 rpm)  [en tus ensayos: ~17 rad/s a 12,35 V]\n', w0);
fprintf(' i vacío    %5.2f      0,11 A  [*]\n', i0);
fprintf(' i bloqueo  %5.2f      5,2 A\n', ist);
fprintf(' par bloq.  %5.2f      2,65 N m\n', tst);
fprintf(' [*] La fricción de Coulomb identificada incluye la de la rueda mecanum.\n');

% Envolvente par-velocidad y límites del driver
w = linspace(0, 18, 200);
figure('Name','P00 Motor: par-velocidad');
plot(w, motor_par_max(w, P, 12, inf), 'k', w, motor_par_max(w, P, 12, M.Imax), 'r', ...
     w, motor_par_max(w, P, 12, M.Ipk), 'm--', w, motor_par_max(w, P, 7.4, inf), 'b-.'); hold on;
plot([0 15.7], [2.65 0], 'ko', 'MarkerFaceColor', 'y');
grid on; xlabel('\omega rueda [rad/s]'); ylabel('par en el eje de salida [N m]');
legend('12 V (sólo tensión)', '12 V + TB6612 1,2 A continuos', '12 V + TB6612 3 A pico', ...
       '2S directa (7,4 V)', 'hoja de datos', 'location', 'northeast');
title('El driver (1,2 A) limita el par mucho antes que el motor');
ylim([0 3]);

%% 2. Validación con los ensayos (si están disponibles)
% Ruta a los CSV del repo Identification_DC_Motor_State_Space_with_Matlab
% (en el repo unificado: modelado/motor/identificacion/analysis).
ruta = fullfile(fileparts(mfilename('fullpath')), '..', 'motor', 'identificacion', 'analysis');
f = fullfile(ruta, 'Experimento_M1_steps.csv');
if exist(f, 'file')
    figure('Name','P00 Validación con ensayos');
    for m = 1:4
        D = dlmread(fullfile(ruta, sprintf('Experimento_M%d_steps.csv', m)), ',', 1, 0);
        t = (D(:,1) - D(1,1))/1000; Vn = D(1,3);
        u = D(:,2)/4096*Vn; wm = D(:,5); im = D(:,6)/1000; im = im - min(im(1:10));
        [ws, is] = motor_sim(u, 0.025, P, m);   % cada motor con sus parámetros (el INA muestrea la corriente)
        subplot(2,4,m); plot(t, wm, 'r', t, ws, 'k'); grid on; title(sprintf('M%d velocidad', m));
        if m == 1, ylabel('\omega [rad/s]'); legend('medida','modelo','location','northwest'); end
        subplot(2,4,4+m); plot(t, im, 'r', t, is.*u/Vn, 'k'); grid on; title('i batería = duty i');
        if m == 1, ylabel('i [A]'); end
        xlabel('t [s]');
        fprintf('M%d: RMSE w = %.2f rad/s, RMSE i_bat = %.3f A\n', m, ...
            sqrt(mean((ws-wm).^2)), sqrt(mean((is.*u/Vn - im).^2)));
    end
else
    fprintf('\n(No se han encontrado los ensayos en %s; se omite la validación.)\n', ruta);
end

%% 3. Variabilidad entre los 4 motores (ensayos en escalón)
% Los 4 motores son del mismo modelo pero no son iguales. Aquí se ve de tres formas:
%  (a) curva estática tensión -> velocidad de cada motor;
%  (b) un modelo local de primer orden por escalón (4 motores x 8 escalones de subida,
%      como los 28 modelos de models_identified.png): ganancia K y constante de tiempo tau;
%  (c) los parámetros físicos reidentificados de cada motor (params_robot.m).
% Un modelo local w[k+1] = a w[k] + b u[k] se ajusta por mínimos cuadrados en
% cada escalón:  tau = -Ts/ln(a),  K = b/(1-a)  [rad/s por V].
if exist(f, 'file')
    col = lines(4); Ts = 0.025;
    figure('Name','P00 Variabilidad entre motores');
    K = nan(4,8); tau = K; Ulev = K;
    for m = 1:4
        D = dlmread(fullfile(ruta, sprintf('Experimento_M%d_steps.csv', m)), ',', 1, 0);
        Vn = D(1,3); u = D(:,2)/4096*Vn; wm = D(:,5);
        % (a) régimen permanente de cada nivel (segunda mitad del escalón)
        niv = unique(u(u > 0)); wss = zeros(size(niv));
        for j = 1:numel(niv)
            idx = find(u == niv(j)); wss(j) = mean(wm(idx(round(end/2):end)));
        end
        subplot(2,2,1); hold on; plot([0; niv], [0; wss], 'o-', 'Color', col(m,:));
        % (b) modelo local por escalón: desde el cambio de nivel hasta el siguiente
        cambios = find(diff(u) ~= 0) + 1;
        j = 0;
        for c = 1:numel(cambios)
            k0 = cambios(c) - 1;
            if u(k0+1) <= u(k0) || j >= size(K,2), continue; end   % sólo escalones de subida
            k1 = min(numel(u), k0 + 120);
            if c < numel(cambios), k1 = min(k1, cambios(c+1) - 1); end
            y = wm(k0+1:k1); x = [wm(k0:k1-1) u(k0:k1-1)];
            th = x \ y; a = th(1); b = th(2);
            if a > 0 && a < 1
                j = j + 1; K(m,j) = b/(1-a); tau(m,j) = -Ts/log(a); Ulev(m,j) = u(k0+1);
            end
        end
        subplot(2,2,2); hold on; plot(Ulev(m,:), K(m,:), 'o-', 'Color', col(m,:));
        subplot(2,2,3); hold on; plot(Ulev(m,:), 1e3*tau(m,:), 'o-', 'Color', col(m,:));
        fprintf('M%d: w(%.2f V) = %.2f rad/s; K = %.2f..%.2f rad/s/V; tau = %.0f..%.0f ms\n', ...
            m, niv(end), wss(end), min(K(m,:)), max(K(m,:)), 1e3*min(tau(m,:)), 1e3*max(tau(m,:)));
    end
    subplot(2,2,1); grid on; xlabel('u [V]'); ylabel('\omega permanente [rad/s]');
    title('Curva estática'); legend('M1','M2','M3','M4','location','northwest');
    subplot(2,2,2); grid on; xlabel('u del escalón [V]'); ylabel('K [rad/s/V]'); title('Ganancia local');
    subplot(2,2,3); grid on; xlabel('u del escalón [V]'); ylabel('\tau [ms]'); title('Constante de tiempo local');
    % (c) parámetros físicos de cada motor, normalizados a la media
    subplot(2,2,4);
    Pm = [M.Ke_i(:) M.J_i(:) M.tc_i(:)]; Pm = Pm./mean(Pm, 1);
    bar(100*(Pm - 1)); grid on; set(gca, 'XTickLabel', {'M1','M2','M3','M4'});
    ylabel('desviación [%]'); legend('K_e','J','\tau_c','location','best');
    title('Parámetros físicos de cada motor');
    fprintf('\nDispersión respecto a la media: Ke %.1f %%, J %.1f %%, tc %.0f %% (máx.)\n', ...
        100*max(abs(Pm(:,1)-1)), 100*max(abs(Pm(:,2)-1)), 100*max(abs(Pm(:,3)-1)));
    fprintf('La ganancia local K crece con la tensión: es la fricción de Coulomb (una\n');
    fprintf('"zona muerta" de R tc/Kt ~ %.2f V). Un modelo lineal único no la reproduce;\n', M.R*M.tc/M.Kt);
    fprintf('el modelo físico con tc sí (por eso salen 28 modelos lineales distintos).\n');
end

%% 4. Validación cruzada con el chirp
% Los parámetros se ajustaron con los escalones; el chirp (400 s, frecuencia y
% amplitud variables) es un ensayo DISTINTO, así que sirve para validar.
% Se compara el modelo de cada motor con el modelo nominal (medio).
fc = fullfile(ruta, 'Experimento_M1_chirp.csv');
if exist(fc, 'file')
    figure('Name','P00 Validación con el chirp');
    fprintf('\nChirp (validación):      RMSE w modelo propio | modelo medio\n');
    for m = 1:4
        D = dlmread(fullfile(ruta, sprintf('Experimento_M%d_chirp.csv', m)), ',', 1, 0);
        t = (D(:,1) - D(1,1))/1000; Vn = D(1,3); u = D(:,2)/4096*Vn; wm = D(:,5);
        Mi = M; Mi.Ke = M.Ke_i(m); Mi.J = M.J_i(m); Mi.tc = M.tc_i(m);
        ws  = motor_sim_disc(u, 0.025, Mi);
        wsn = motor_sim_disc(u, 0.025, M);
        fprintf('  M%d                       %.2f rad/s     | %.2f rad/s\n', m, ...
            sqrt(mean((ws-wm).^2)), sqrt(mean((wsn-wm).^2)));
        subplot(4,1,m); plot(t, wm, 'r', t, ws, 'k'); grid on; ylabel(sprintf('M%d \\omega', m));
        if m == 1, title('Chirp: medida (rojo) y modelo de cada motor (negro)'); end
    end
    xlabel('t [s]');
    % Zoom: los 4 motores superpuestos con la misma entrada
    figure('Name','P00 Chirp, 4 motores superpuestos'); hold on; grid on;
    for m = 1:4
        D = dlmread(fullfile(ruta, sprintf('Experimento_M%d_chirp.csv', m)), ',', 1, 0);
        t = (D(:,1) - D(1,1))/1000; sel = t >= 345 & t <= 365;
        plot(t(sel), D(sel,5), 'Color', col(m,:));
    end
    xlabel('t [s]'); ylabel('\omega [rad/s]'); legend('M1','M2','M3','M4','location','best');
    title('Misma entrada, cuatro motores (detalle de 20 s del chirp)');
end
