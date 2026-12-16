function C = pi_rueda_diseno(P, wn, zeta, Jeff)
%PI_RUEDA_DISENO  Ganancias del PI de rueda por asignación de polos.
%   Planta de primer orden (despreciando Lm, que es ~2 ms frente a ~50 ms):
%       Jeff w' = Kt/R (u - Ke w)   =>   w' = -a w + bu u
%       a = Kt Ke/(R Jeff),  bu = Kt/(R Jeff)
%   Con PI  u = Kp e + Ki int(e):   s^2 + (a + bu Kp) s + bu Ki = s^2 + 2 zeta wn s + wn^2
%   Jeff: inercia vista por la rueda. Rueda en el aire: Jeff = J. En el suelo
%   (sin deslizar) aumenta con la masa del robot; ver p04_pi_rueda.m.
if nargin < 4, Jeff = P.mot.J; end
M = P.mot;
a  = M.Kt*M.Ke/(M.R*Jeff);
bu = M.Kt/(M.R*Jeff);
C.Kp  = max(0, (2*zeta*wn - a)/bu);
C.Ki  = wn^2/bu;
C.Kaw = C.Ki/max(C.Kp, 1e-3);   % retrocálculo: 1/Tt con Tt = Ti = Kp/Ki
C.aw  = 'retrocalculo';
C.limI = false; C.Imax = M.Ipk;
C.ff  = true;
C.a = a; C.bu = bu; C.wn = wn; C.zeta = zeta;
end
