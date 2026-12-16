%% P04 - Control PI de velocidad de rueda (40 Hz) con saturación y antiwindup
% Es el lazo que corre en el Arduino Due. Planta por rueda (despreciando Lm):
%       Jeff w' = (Kt/R)(u - Ke w) - tc sign(w)
%   -> primer orden  w' = -a w + bu u,   a = Kt Ke/(R Jeff),  bu = Kt/(R Jeff)
% PI por asignación de polos (pi_rueda_diseno.m) + prealimentación u_ff = Ke w_ref.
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
wn = 12; zeta = 0.9;
C  = pi_rueda_diseno(P, wn, zeta, M.J);
fprintf('Planta en el aire : a = %.1f 1/s, bu = %.1f rad/s^2/V\n', C.a, C.bu);
fprintf('PI: Kp = %.3f V/(rad/s), Ki = %.2f V/rad  (wn = %d rad/s, zeta = %.1f)\n', C.Kp, C.Ki, wn, zeta);
fprintf('Ts = %.0f ms -> wn*Ts = %.2f (debe ser << 1 para que valga el diseño continuo)\n', 1e3*P.Ts, wn*P.Ts);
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

fprintf('Antiwindup: sin él, al bajar la referencia a 5 rad/s el motor sigue a tope\n');
fprintf('casi 0,3 s (el integrador tiene que "descargarse"). Con integración condicional\n');
fprintf('o retrocálculo responde al momento.\n');
fprintf('Ojo con wn: el encoder mide la velocidad MEDIA del periodo anterior (retardo\n');
fprintf('~1,5 Ts). Con wn = 20 rad/s ese retardo ya provoca sobreoscilación; wn = 12 va bien.\n\n');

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
