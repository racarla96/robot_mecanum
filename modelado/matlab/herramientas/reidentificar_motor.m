%% REIDENTIFICAR_MOTOR - Ajuste de Ke, J, Lm, tc y b con los ensayos en escalón
% Reproduce los valores de params_robot.m a partir de los CSV del repo
% Identification_DC_Motor_State_Space_with_Matlab (Experimento_Mx_steps.csv).
%
% Claves del ajuste:
%  1) El INA219 está en el lado de la batería: mide i_bat = duty * i_motor.
%     Se compara la medida con duty * i_simulada.
%  2) Kt y J no se pueden separar con la rueda en el aire (sólo Kt/J), así que
%     R y Kt se fijan con la hoja de datos (5,2 A y 2,65 N·m de bloqueo a 12 V).
%  3) Discretización exacta (expm) de la parte lineal a 25 ms, con la fricción
%     de Coulomb como entrada retenida -> cada simulación cuesta milisegundos.
% Sólo usa fminsearch (sin toolboxes).
clear; clc;
here = fileparts(mfilename('fullpath'));
addpath(fullfile(here, '..', 'lib'));
ruta = fullfile(here, '..', '..', 'motor', 'identificacion', 'analysis');
R = 2.3; Kt = 0.51; Ts = 0.025;
res = zeros(4, 5);
for m = 1:4
    D = dlmread(fullfile(ruta, sprintf('Experimento_M%d_steps.csv', m)), ',', 1, 0);
    Vn = D(1,3); duty = D(:,2)/4096; u = duty*Vn;
    wm = D(:,5); im = D(:,6)/1000; im = im - min(im(1:10));
    % p = [Ke, J, Lm, tc, b] en escala logarítmica para que sean positivos
    coste = @(lp) error_motor(exp(lp), R, Kt, Ts, u, duty, wm, im);
    lp0 = log([0.7 0.008 0.005 0.1 1e-3]);
    opts = optimset('MaxFunEvals', 4000, 'MaxIter', 4000, 'TolX', 1e-6, 'TolFun', 1e-9);
    lp = fminsearch(coste, lp0, opts);
    res(m,:) = exp(lp);
    fprintf('M%d: Ke = %.3f  J = %.5f  Lm = %.4f  tc = %.3f  b = %.1e   (coste %.4f)\n', m, res(m,:), coste(lp));
end
fprintf('Media: Ke = %.3f  J = %.5f  Lm = %.4f  tc = %.3f  b = %.1e\n', mean(res,1));
