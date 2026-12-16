%% P01 - Cinemática del robot mecanum
% Convención (igual que docs/modelo_y_estimacion.md y mecanum_drive_controller):
%   ruedas FL, FR, RL, RR;  nu = [vx; vy; wz] en ejes del robot (x adelante, y izquierda)
%
%   Cinemática INVERSA (qué velocidad debe llevar cada rueda):
%       w = (1/r) J nu,     J = [1 -1 -(lx+ly);  1 1 (lx+ly);  1 1 -(lx+ly);  1 -1 (lx+ly)]
%
%   Cinemática DIRECTA (odometría a partir de los encoders): 4 ecuaciones y 3
%   incógnitas -> mínimos cuadrados con la pseudoinversa
%       nu = r J^+ w,    J^+ = (J'J)^-1 J' = (1/4) [ 1  1  1  1;
%                                                -1  1  1 -1;
%                                                [-1 1 -1 1]/(lx+ly) ]
%
%   De dónde sale cada fila: el rodillo de la rueda i sólo transmite fuerza en
%   la dirección n_i perpendicular a su eje (a 45º). La ligadura de rodadura es
%       n_i' * (velocidad del punto de contacto) = n_i' * [r w_i; 0]
%   y con n_i = (1, +-1)/sqrt(2) y la posición (+-lx, +-ly) de cada rueda sale
%   r w_i = vx +- vy +- (lx+ly) wz.
%
%   Pose en el mundo (cuerpo -> mundo):
%       X' = vx cos(th) - vy sin(th),  Y' = vx sin(th) + vy cos(th),  th' = wz
clear; close all; clc;
addpath(fullfile(fileparts(mfilename('fullpath')), 'lib')); startup_mecanum();
P = params_robot();
J = mecanum_J(P);

%% 1. Propiedades de J
disp('J ='); disp(J);
disp('J''*J (diagonal -> los 3 ejes están desacoplados):'); disp(J'*J);
n0 = null(J'); n0 = n0/max(abs(n0));
fprintf('Espacio nulo de J'' (combinación de ruedas que NO mueve el robot): [%g %g %g %g]\n', n0);
fprintf('  -> con 4 ruedas sobra una: si las ruedas no cumplen w en Im(J), deslizan.\n');
fprintf('  -> la odometría (J^+) proyecta y descarta esa componente.\n\n');

%% 2. Movimientos básicos
movs = {'adelante', [0.3;0;0]; 'lateral izq.', [0;0.3;0]; 'diagonal', [0.3;0.3;0];
        'giro', [0;0;1]; 'adelante+giro', [0.3;0;1]};
fprintf('%-15s %8s %8s %8s %8s   [rad/s]\n', 'movimiento', 'FL', 'FR', 'RL', 'RR');
for k = 1:size(movs,1)
    w = cin_inversa(movs{k,2}, P);
    fprintf('%-15s %8.2f %8.2f %8.2f %8.2f\n', movs{k,1}, w);
end
fprintf('Diagonal: dos ruedas paradas y dos al doble -> es la dirección "cara" (ver p02).\n');

%% 3. Simulación cinemática: trasladarse y girar a la vez
% Un robot holónomo puede seguir una recta en el mundo mientras gira sobre sí
% mismo. Para ello la velocidad en ejes del CUERPO debe girar en sentido
% contrario:  nu_xy = R(th)' * v_mundo.
Ts = P.Ts; t = 0:Ts:8; N = numel(t);
v_mundo = [0.25; 0]; wz = 0.8;
x1 = zeros(3,N); x2 = zeros(3,N);
for k = 1:N-1
    % (a) nu constante en el cuerpo -> arco de circunferencia
    nu = [v_mundo; wz];
    x1(:,k+1) = x1(:,k) + Ts*[rotz2(x1(3,k))*nu(1:2); nu(3)];
    % (b) nu = R(th)' v_mundo -> recta en el mundo girando
    nu = [rotz2(x2(3,k))'*v_mundo; wz];
    x2(:,k+1) = x2(:,k) + Ts*[rotz2(x2(3,k))*nu(1:2); nu(3)];
end
figure('Name','P01 Cinemática'); subplot(1,2,1); hold on; axis equal; grid on;
plot(x1(1,:), x1(2,:), 'b', x2(1,:), x2(2,:), 'r');
for k = 1:40:N, dibujar_robot(x2(:,k), P, 'r'); dibujar_robot(x1(:,k), P, 'b'); end
legend('nu constante en el cuerpo', 'nu = R(th)^T v_{mundo}', 'location', 'southoutside');
xlabel('X [m]'); ylabel('Y [m]'); title('Trasladar y girar a la vez');

%% 4. Odometría con encoders reales (cuantización 4480 cuentas/vuelta, 40 Hz)
% Se mueve el robot en un cuadrado con giro y se reconstruye la pose sólo
% con los encoders (cinemática directa). Sin deslizamiento, el único error es
% la cuantización y la discretización de la integral.
T = 0:Ts:20; N = numel(T); x = zeros(3,N); xo = x; thw = zeros(4,1); cnt = zeros(4,1);
for k = 1:N-1
    fase = floor(T(k)/5);
    v = 0.3*[cos(fase*pi/2); sin(fase*pi/2)];           % lados del cuadrado (mundo)
    nu = [rotz2(x(3,k))'*v; 0.3];                        % gira a 0,3 rad/s mientras tanto
    w = cin_inversa(nu, P);
    x(:,k+1) = x(:,k) + Ts*[rotz2(x(3,k)+nu(3)*Ts/2)*nu(1:2); nu(3)];
    thw = thw + Ts*w;
    [wm, cnt] = encoder_medida(thw, cnt, P);
    nuo = cin_directa(wm, P);
    xo(:,k+1) = xo(:,k) + Ts*[rotz2(xo(3,k)+nuo(3)*Ts/2)*nuo(1:2); nuo(3)];
end
subplot(1,2,2); plot(x(1,:), x(2,:), 'k', xo(1,:), xo(2,:), 'r--'); axis equal; grid on;
legend('real', 'odometría (encoders)', 'location', 'southoutside'); title('Odometría');
xlabel('X [m]'); ylabel('Y [m]');
fprintf('\nError final de odometría sin deslizamiento: %.1f mm, %.2f grados\n', ...
    1e3*norm(x(1:2,end)-xo(1:2,end)), 180/pi*(x(3,end)-xo(3,end)));
fprintf('  La cuantización NO se acumula: las diferencias de cuentas se telescopan y el\n');
fprintf('  ángulo de cada rueda queda bien a 1 cuenta. La deriva real de la odometría\n');
fprintf('  viene del deslizamiento de los rodillos (ver p03 y p08).\n');
fprintf('Resolución de velocidad del encoder a 40 Hz: %.3f rad/s (%.1f mm/s)\n', ...
    2*pi/(P.cpr*Ts), 1e3*P.r*2*pi/(P.cpr*Ts));
