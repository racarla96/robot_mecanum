function [A, b] = limites_cuerpo(P, wmax)
%LIMITES_CUERPO  Región admisible de velocidades del cuerpo como poliedro A*nu <= b.
%   |w_i| <= wmax  <=>  |J_i * nu| <= r*wmax  para cada rueda i.
%   Con la J del mecanum resulta el octaedro (deformado)
%        |vx| + |vy| + (lx+ly)|wz| <= r*wmax
%   pero escrito con las 8 caras de las 4 ruedas (+ y -).
if nargin < 2, wmax = P.wmax; end
J = mecanum_J(P);
A = [J; -J];
b = P.r*wmax*ones(8,1);
end
