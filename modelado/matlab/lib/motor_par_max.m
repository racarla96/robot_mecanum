function [tau_max, tau_V, tau_I] = motor_par_max(w, P, Vbus, Imax)
%MOTOR_PAR_MAX  Par máximo en el eje de salida en función de la velocidad (envolvente).
%   Límite por tensión :  tau_V = Kt*(Vbus - Ke*w)/R - tc     (recta par-velocidad)
%   Límite por corriente:  tau_I = Kt*Imax - tc               (driver TB6612)
%   tau_max = min(tau_V, tau_I).
if nargin < 3 || isempty(Vbus), Vbus = P.Vbus; end
if nargin < 4 || isempty(Imax), Imax = P.mot.Imax; end
M = P.mot;
tau_V = M.Kt*(Vbus - M.Ke*w)/M.R - M.tc - M.b*w;
tau_I = (M.Kt*Imax - M.tc - M.b*w).*ones(size(w));
tau_max = min(tau_V, tau_I);
end
