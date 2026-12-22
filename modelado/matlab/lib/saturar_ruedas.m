function [w_sat, k] = saturar_ruedas(w, wmax, modo)
%SATURAR_RUEDAS  Aplica el límite |w_i| <= wmax a un vector de 4 ruedas.
%   modo = 'recorte' : cada rueda se recorta por separado (lo que hace un
%                      driver/PWM saturado). CAMBIA la dirección del movimiento.
%   modo = 'escalado': se escalan las 4 ruedas por el mismo factor k <= 1.
%                      CONSERVA la dirección (y la curvatura) y sólo reduce
%                      el módulo.
%   k es el factor de escalado aplicado (1 si no satura).
if nargin < 3, modo = 'escalado'; end
switch lower(modo)
    case 'recorte'
        w_sat = min(max(w, -wmax), wmax);
        k = 1;
    case 'escalado'
        k = min(1, wmax ./ max(abs(w), [], 1));   % un factor por columna
        w_sat = w .* k;
    otherwise
        error('modo desconocido: %s', modo);
end
end
