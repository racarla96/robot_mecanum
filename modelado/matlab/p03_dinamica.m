%% P03 - Modelo dinámico: cinemático vs dinámico sin deslizamiento vs con deslizamiento
% Tres niveles de modelo (lib/robot_rhs.m):
%   (a) Cinemático: las ruedas giran a lo que se les pide y el cuerpo obedece.
%   (b) Dinámico sin deslizamiento (Lagrange):
%         (Mb + Jw/r^2 J'J) nu' = (1/r) J' tau + [m wz vy; -m wz vx; 0]
%         tau = Kt i - tc sign(w) - b w,   Lm i' = u - R i - Ke w,   w = J nu / r
%   (c) Dinámico con deslizamiento: cada rodillo transmite una fuerza de
%       rozamiento f_i = mu N tanh(s_i/eps) en la dirección perpendicular a su
%       eje, con s_i = (J_i nu - r w_i)/sqrt(2) la velocidad de deslizamiento.
%
% Modelo LINEAL de control (el de docs/modelo_y_estimacion.md, sección 3.3):
% despreciando Lm, tc, b y Coriolis en (b):
%       Mt nu' = -(Kt Ke/(R r^2)) J'J nu + (Kt/(R r)) J' u
% Como J'J = diag(4, 4, 4L^2) y Mt es diagonal, cada eje es un primer orden.
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot(); J = mecanum_J(P); r = P.r; M = P.mot;

%% 1. Modelo lineal desacoplado y constantes de tiempo
Mt = diag([P.m P.m P.Iz]) + (M.J/r^2)*(J'*J);
kw = M.Kt*M.Ke/M.R; ku = M.Kt/M.R;
Alin = -Mt \ (kw/r^2*(J'*J));   Blin = Mt \ (ku/r*J');
tau = -1./diag(Alin);
fprintf('Constantes de tiempo del modelo lineal:\n');
fprintf('  vx: %.0f ms   vy: %.0f ms   wz: %.0f ms\n', 1e3*tau);
fprintf('  rueda en el aire: %.0f ms\n', 1e3*M.J*M.R/(M.Kt*M.Ke));
fprintf('  -> el robot sólo hace la rueda ~%.0f %% más lenta: la inercia del rotor\n', 100*(tau(1)/(M.J*M.R/(M.Kt*M.Ke))-1));
fprintf('     reflejada (J = %.4f) pesa más que la masa del robot (m r^2/4 = %.4f).\n\n', M.J, P.m*r^2/4);
sys_lin = ss(Alin, Blin, eye(3), zeros(3,4));
disp('Modelo lineal (estado nu, entrada u de las 4 ruedas): A ='); disp(Alin);

%% 2. Escalón de tensión moderado (6 V adelante, luego lateral)
Ts = P.Ts; T = 0:Ts:3; N = numel(T);
U = zeros(4, N);
U(:, T >= 0.1 & T < 1.5) = 6;                         % adelante
U(:, T >= 1.5) = repmat(6*[-1; 1; 1; -1], 1, sum(T >= 1.5));   % lateral
modelos = {'sin_deslizamiento', 'deslizamiento'};
res = struct();
for m = 1:2
    x = robot_estado0([], [], P); X = zeros(14, N);
    for k = 1:N
        X(:,k) = x; x = robot_paso(x, U(:,k), P, modelos{m}, Ts);
    end
    res.(modelos{m}) = X;
end
% Lineal (b simplificado) y cinemático ideal (rueda = (u - R tc/Kt)/Ke instantáneamente)
Xl = lsim(sys_lin, U', T)';
nu_cin = cin_directa((U - sign(U)*M.R*M.tc/M.Kt)/M.Ke, P);

figure('Name','P03 Escalón 6 V');
subplot(2,1,1); hold on; grid on;
plot(T, nu_cin(1,:), 'k:'); plot(T, Xl(1,:), 'g'); plot(T, res.sin_deslizamiento(4,:), 'b'); plot(T, res.deslizamiento(4,:), 'r--');
plot(T, nu_cin(2,:), 'k:'); plot(T, Xl(2,:), 'g'); plot(T, res.sin_deslizamiento(5,:), 'b'); plot(T, res.deslizamiento(5,:), 'r--');
ylabel('v_x, v_y [m/s]'); legend('cinemático', 'lineal (docs 3.3)', 'sin deslizamiento', 'con deslizamiento', 'location', 'east');
title('6 V: adelante y luego lateral');
subplot(2,1,2); plot(T, res.deslizamiento(11:14,:)); grid on; ylabel('i [A]'); xlabel('t [s]');
legend('FL','FR','RL','RR'); title('Corrientes (modelo con deslizamiento)');

%% 3. Escalón brusco a 12 V: aparece el deslizamiento
U2 = zeros(4, N); U2(:, T >= 0.1) = 12;
for m = 1:2
    x = robot_estado0([], [], P); X = zeros(14, N);
    for k = 1:N, X(:,k) = x; x = robot_paso(x, U2(:,k), P, modelos{m}, Ts); end
    res2.(modelos{m}) = X;
end
Xs = res2.deslizamiento;
s = (J*Xs(4:6,:) - r*Xs(7:10,:))/sqrt(2);
figure('Name','P03 Escalón 12 V');
subplot(3,1,1); hold on; grid on;
plot(T, r*Xs(7,:), 'r'); plot(T, Xs(4,:), 'k'); plot(T, res2.sin_deslizamiento(4,:), 'b--');
ylabel('[m/s]'); legend('r \omega rueda FL', 'v_x cuerpo', 'v_x sin deslizamiento', 'location', 'southeast');
title('12 V de golpe: la rueda gira más rápido de lo que avanza el robot');
subplot(3,1,2); plot(T, s(1,:)); grid on; ylabel('desliz. [m/s]');
subplot(3,1,3); plot(T, Xs(11,:)); grid on; ylabel('i FL [A]'); xlabel('t [s]');
fprintf('Escalón 12 V: corriente de pico %.1f A (driver: 1,2 A cont., 3 A pico)\n', max(Xs(11,:)));
fprintf('              deslizamiento máximo %.2f m/s; aceleración máx. del cuerpo %.2f m/s^2\n', ...
    max(abs(s(1,:))), max(diff(Xs(4,:))/Ts));
fprintf('  -> sin límite de corriente/rampa, el robot patina al arrancar y se pasa del\n');
fprintf('     límite del TB6612: hace falta limitar la aceleración (p04, p06).\n');

%% 4. Suelo deslizante: mismo comando, distinto mu
figure('Name','P03 Rozamiento'); hold on; grid on;
mus = [0.6 0.3 0.1];
for mu = mus
    P2 = P; P2.cont.mu = mu;
    x = robot_estado0([], [], P2); vx = zeros(1, N);
    for k = 1:N, vx(k) = x(4); x = robot_paso(x, U2(:,k), P2, 'deslizamiento', Ts); end
    plot(T, vx);
end
legend('\mu = 0,6', '\mu = 0,3', '\mu = 0,1', 'location', 'southeast');
xlabel('t [s]'); ylabel('v_x [m/s]'); title('Arranque a 12 V según el suelo');
