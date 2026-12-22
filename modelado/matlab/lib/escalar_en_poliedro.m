function [d_esc, alfa] = escalar_en_poliedro(d, A, b)
%ESCALAR_EN_POLIEDRO  Mayor alfa en (0,1] tal que alfa*d cumple A*(alfa*d) <= b (b > 0).
%   Escala el vector d conservando su DIRECCIÓN hasta que toca el borde del
%   poliedro {A x <= b} (que contiene el origen). Es la versión "en el cuerpo"
%   del escalado de ruedas de saturar_ruedas(...,'escalado').
Ad = A*d;
idx = Ad > 0;
alfa = min([1; b(idx)./Ad(idx)]);
d_esc = alfa*d;
end
