function C = pi_rueda_diseno(P, p_rapido, p_lento, Jeff)
%PI_RUEDA_DISENO  PI de rueda de dos grados de libertad (prealimentación + PI).
%   Planta de primer orden (despreciando Lm, ~2 ms frente a ~54 ms):
%       Jeff w' = Kt/R (u - Ke w)   =>   w' = -a w + bu u
%       a = Kt Ke/(R Jeff),  bu = Kt/(R Jeff)
%   Control:  u = Ke w_ref + R tc/Kt sign(w_ref)  +  Kp e + Ki int(e)
%   La PREALIMENTACIÓN ya pone la rueda en la velocidad pedida; el PI sólo
%   corrige lo que el modelo no explica (carga, dispersión, fricción). Por eso
%   se colocan los dos polos del lazo muy separados:
%       s^2 + (a + bu Kp) s + bu Ki = (s + p_rapido)(s + p_lento)
%   - p_rapido (~30 rad/s): rechaza perturbaciones deprisa.
%   - p_lento  (~1 rad/s): integrador "suave". Si el integrador es rápido
%     (p.ej. wn = 12, zeta = 0.9 como un PI clásico) se carga durante la subida
%     que ya hace la prealimentación y la rueda se pasa un 35 %.
%   Jeff: inercia vista por la rueda. En el aire, Jeff = J; en el suelo es mayor.
if nargin < 2 || isempty(p_rapido), p_rapido = 30; end
if nargin < 3 || isempty(p_lento),  p_lento  = 1;  end
if nargin < 4, Jeff = P.mot.J; end
M = P.mot;
a  = M.Kt*M.Ke/(M.R*Jeff);
bu = M.Kt/(M.R*Jeff);
C.Kp  = max(0, (p_rapido + p_lento - a)/bu);
C.Ki  = p_rapido*p_lento/bu;
C.Kaw = C.Ki/max(C.Kp, 1e-3);   % retrocálculo: 1/Tt con Tt = Ti = Kp/Ki
C.aw  = 'condicional';
C.limI = false; C.Imax = M.Ipk;
C.ff  = true;
C.a = a; C.bu = bu; C.p = [p_rapido p_lento];
end
