%% P04 - Control PI de velocidad de rueda (40 Hz) con saturación y antiwindup
% Es el lazo que corre en el Arduino Due. Planta por rueda (despreciando Lm):
%       Jeff w' = (Kt/R)(u - Ke w) - tc sign(w)
%   -> primer orden  w' = -a w + bu u,   a = Kt Ke/(R Jeff),  bu = Kt/(R Jeff)
% Control de 2 grados de libertad (pi_rueda_diseno.m):
%   prealimentación u_ff = Ke w_ref (+ fricción)  +  PI sobre el error,
% con los polos del PI muy separados (uno rápido para perturbaciones y uno
% lento para el integrador). Se compara con un PI "clásico" (wn, zeta).
%
% Tres efectos de saturación que se ven aquí:
%   1) WINDUP: si u satura, el integrador sigue acumulando error y luego
%      sobreoscila. Antiwindup por retrocálculo: xi += Ts(Ki e + Kaw (u_sat - u)).
%   2) LÍMITE DE CORRIENTE: banda |u - Ke w| <= R Imax (p02). Limita la
%      aceleración de forma natural y protege el TB6612.
%   3) La referencia por encima de wmax no se puede seguir nunca: hay que
%      saturarla ANTES (en la cinemática, p02/p05), no dejar que lo haga el PI.
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot(); M = P.mot; J = mecanum_J(P); r = P.r;

%% 1. Diseño
Jsuelo = M.J + P.m*r^2/4;           % inercia vista por una rueda con el robot en el suelo (avance)
C  = pi_rueda_diseno(P, 30, 1, M.J);
fprintf('Planta en el aire : a = %.1f 1/s, bu = %.1f rad/s^2/V\n', C.a, C.bu);
fprintf('PI 2GDL: Kp = %.3f V/(rad/s), Ki = %.2f V/rad  (polos en -30 y -1 rad/s)\n', C.Kp, C.Ki);
fprintf('Ts = %.0f ms -> p_rapido*Ts = %.2f (debe ser < 1 para que valga el diseño continuo)\n', 1e3*P.Ts, 30*P.Ts);
% PI clásico (sin separar polos) para comparar: s^2 + 2 zeta wn s + wn^2
wn = 12; zeta = 0.9;
Ccl = C; Ccl.Kp = max(0, (2*zeta*wn - C.a)/C.bu); Ccl.Ki = wn^2/C.bu;
fprintf('PI clásico (wn = %d, zeta = %.1f): Kp = %.3f, Ki = %.2f\n', wn, zeta, Ccl.Kp, Ccl.Ki);
% Comprobación en tiempo discreto (ZOH)
s = tf('s');
G  = C.bu/(s + C.a);
Gd = c2d(G, P.Ts, 'zoh');
Kd = C.Kp + C.Ki*P.Ts*tf([1 0], [1 -1], P.Ts);    % PI discreto (Euler hacia atrás)
fprintf('Polos en lazo cerrado discreto: '); fprintf('%.3f%+.3fi  ', [real(pole(feedback(Kd*Gd,1))) imag(pole(feedback(Kd*Gd,1)))]'); fprintf('\n');
Gs = (C.bu*M.J/Jsuelo)/(s + C.a*M.J/Jsuelo);
fprintf('En el suelo la planta es más lenta (a = %.1f): el mismo PI sigue siendo estable.\n\n', C.a*M.J/Jsuelo);

%% 2. Escalones de referencia con el robot completo (sin deslizamiento)
Ts = P.Ts; T = 0:Ts:4; N = numel(T);
wref_t = @(t) (t >= 0.2 & t < 2)*8 + (t >= 2)*20;     % 20 rad/s > wmax: imposible
casos = {'ninguno', 'condicional', 'retrocalculo'};
figure('Name','P04 PI y antiwindup');
for c = 1:3
    Cc = C; Cc.aw = casos{c};
    x = robot_estado0([], [], P); S.xi = zeros(4,1); thw = zeros(4,1); cnt = thw; wm = thw;
    W = zeros(1,N); U = W; I = W;
    for k = 1:N
        wr = wref_t(T(k))*ones(4,1);
        if T(k) >= 3, wr = 5*ones(4,1); end           % vuelve a una referencia alcanzable
        [u, S] = pi_rueda(wr, wm, S, Cc, P);
        u = driver_pwm(u, P);
        w0 = x(7:10); x = robot_paso(x, u, P, 'sin_deslizamiento', Ts);
        thw = thw + Ts*(w0 + x(7:10))/2; [wm, cnt] = encoder_medida(thw, cnt, P);
        W(k) = x(7); U(k) = u(1); I(k) = x(11);
    end
    subplot(3,1,1); hold on; plot(T, W);
    subplot(3,1,2); hold on; plot(T, U);
    subplot(3,1,3); hold on; plot(T, I);
end
subplot(3,1,1); plot(T, arrayfun(@(t) (t<3)*wref_t(t) + (t>=3)*5, T), 'k--'); grid on;
ylabel('\omega [rad/s]'); legend('sin antiwindup', 'integración condicional', 'retrocálculo', 'referencia', 'location', 'northwest');
title('Referencia imposible (20 rad/s) entre 2 y 3 s');
subplot(3,1,2); grid on; ylabel('u [V]');
subplot(3,1,3); grid on; ylabel('i [A]'); xlabel('t [s]');

fprintf('Antiwindup: sin él, el integrador se carga mientras la referencia es imposible\n');
fprintf('y al bajar a 5 rad/s la rueda tarda más de 1 s en llegar (el integrador lento\n');
fprintf('tiene que "descargarse"). Con integración condicional o retrocálculo llega enseguida.\n');
fprintf('Ojo: el encoder mide la velocidad MEDIA del periodo anterior (retardo ~1,5 Ts),\n');
fprintf('así que el polo rápido no puede subir mucho más de ~30 rad/s a 40 Hz.\n\n');

%% 3. Limitación de corriente en el firmware
figure('Name','P04 Límite de corriente');
Cc = C; Cc.limI = true;
etiquetas = {};
for Im = [inf M.Ipk M.Imax]
    Cc.Imax = Im;
    x = robot_estado0([], [], P); S.xi = zeros(4,1); thw = zeros(4,1); cnt = thw; wm = thw;
    W = zeros(1,N); I = W;
    for k = 1:N
        wr = (T(k) >= 0.2)*14*ones(4,1);
        [u, S] = pi_rueda(wr, wm, S, Cc, P); u = driver_pwm(u, P);
        w0 = x(7:10); x = robot_paso(x, u, P, 'deslizamiento', Ts);
        thw = thw + Ts*(w0 + x(7:10))/2; [wm, cnt] = encoder_medida(thw, cnt, P);
        W(k) = x(7); I(k) = x(11);
    end
    subplot(2,1,1); hold on; plot(T, W); subplot(2,1,2); hold on; plot(T, I);
    etiquetas{end+1} = sprintf('Imax = %.1f A', Im);
end
subplot(2,1,1); grid on; ylabel('\omega FL [rad/s]'); legend(etiquetas, 'location', 'southeast'); xlim([0 1.5]);
title('Escalón a 14 rad/s con límite de corriente (modelo con deslizamiento)');
subplot(2,1,2); grid on; ylabel('i FL [A]'); xlabel('t [s]'); xlim([0 1.5]);
fprintf('Nota: el límite de corriente es una RESTRICCIÓN DE ACELERACIÓN. El MPC (p06)\n');
fprintf('la puede tener en cuenta explícitamente; un PI sólo la sufre.\n');

%% 4. El controlador que lleva hoy el firmware
% firmware/due_ros2serial/lib/robot_core/wheel_controller.h implementa
%     u = Ed(z) e + Ad(z) u_sat(k-1)
% que, sin saturar, es un PI incremental:  C(z) = (0.1 - 0.06586 z^-1)/(1 - z^-1)
% (Kp ~ 0.066 V/(rad/s), Ki ~ 1.37 V/(rad s)). Como realimenta la tensión ya
% saturada, tiene antiwindup implícito. Se compara con el PI diseñado arriba.
Kfw = tf([0.1 -0.06586], [1 -0.99997], P.Ts);
pfw = pole(feedback(Kfw*Gd, 1));
fprintf('\nFirmware: polos en lazo cerrado (rueda en el aire): '); fprintf('%.3f%+.3fi  ', [real(pfw) imag(pfw)]'); fprintf('\n');
fprintf('  -> polo dominante en %.3f: constante de tiempo ~ %.0f ms (PI diseñado: ~ %.0f ms)\n', ...
    max(abs(pfw)), -1e3*P.Ts/log(max(abs(pfw))), 1e3/30);
figure('Name','P04 Controlador del firmware');
T2 = 0:Ts:3; N2 = numel(T2);
for c = 1:3
    x = robot_estado0([], [], P); thw = zeros(4,1); cnt = thw; wm = thw;
    S.xi = zeros(4,1); Sf = struct('e1',thw,'y1',thw,'z1',thw,'up',thw);
    W = zeros(1,N2); U = W;
    for k = 1:N2
        wr = (T2(k) >= 0.2)*8*ones(4,1);
        if c == 1, [u, Sf] = ctrl_rueda_firmware(wr, wm, Sf, P.Vbus);
        elseif c == 2, [u, S] = pi_rueda(wr, wm, S, Ccl, P);
        else,      [u, S]  = pi_rueda(wr, wm, S, C, P); end
        u = driver_pwm(u, P);
        w0 = x(7:10); x = robot_paso(x, u, P, 'sin_deslizamiento', Ts);
        thw = thw + Ts*(w0 + x(7:10))/2; [wm, cnt] = encoder_medida(thw, cnt, P);
        W(k) = x(7); U(k) = u(1);
    end
    subplot(2,1,1); hold on; plot(T2, W); subplot(2,1,2); hold on; plot(T2, U);
end
subplot(2,1,1); plot(T2, 8*(T2 >= 0.2), 'k--'); grid on; ylabel('\omega [rad/s]');
legend('firmware actual', 'PI clásico + prealimentación', 'PI 2GDL + prealimentación', 'referencia', 'location', 'southeast');
title('Escalón de 8 rad/s con el robot en el suelo');
subplot(2,1,2); grid on; ylabel('u [V]'); xlabel('t [s]');
fprintf('Sugerencia: añadir al firmware la prealimentación u_ff = Ke w_ref (+ R tc/Kt sign(w_ref));\n');
fprintf('sin ella el PI del firmware tarda bastante más en llegar a la referencia.\n');
