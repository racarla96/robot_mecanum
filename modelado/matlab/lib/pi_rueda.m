function [u_cmd, S] = pi_rueda(w_ref, w_med, S, C, P, Vbus)
%PI_RUEDA  PI discreto de velocidad de rueda (4 lazos), como en el firmware del Due.
%
%   u = ff + Kp*e + xi,     ff = Ke*w_ref + R*tc/Kt*sign(w_ref)  (prealimentación)
%   Saturación de tensión:  |u| <= Vbus
%   Limitación de corriente (opcional, C.limI): como i ~ (u - Ke*w)/R, limitar
%   la corriente a Imax equivale a mantener u en la banda
%            Ke*w - R*Imax  <=  u  <=  Ke*w + R*Imax
%   Antiwindup (C.aw):
%     'ninguno'         : integrador libre (para ver el windup)
%     'condicional'     : no integra si está saturado y el error empuja hacia fuera
%     'retrocalculo'    : xi += Ts*(Ki*e + Kaw*(u_sat - u))
%
%   S.xi : estado del integrador (4x1).   C: Kp, Ki, Kaw, aw, limI, ff
if nargin < 6, Vbus = P.Vbus; end
M = P.mot; Ts = P.Ts;
e  = w_ref - w_med;
ff = zeros(4,1);
if C.ff, ff = M.Ke*w_ref + M.R*M.tc/M.Kt*sign(w_ref); end
u  = ff + C.Kp*e + S.xi;

lo = -Vbus*ones(4,1); hi = Vbus*ones(4,1);
if C.limI
    lo = max(lo, M.Ke*w_med - M.R*C.Imax);
    hi = min(hi, M.Ke*w_med + M.R*C.Imax);
end
u_sat = min(max(u, lo), hi);

switch C.aw
    case 'ninguno'
        S.xi = S.xi + Ts*C.Ki*e;
    case 'condicional'
        sat = (u ~= u_sat) & (sign(e) == sign(u - u_sat));
        S.xi = S.xi + Ts*C.Ki*e.*(~sat);
    case 'retrocalculo'
        S.xi = S.xi + Ts*(C.Ki*e + C.Kaw*(u_sat - u));
end
u_cmd = u_sat;
end
