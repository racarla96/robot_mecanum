function nu = cin_directa(w, P)
%CIN_DIRECTA  Velocidad del cuerpo [vx;vy;wz] (3xN) a partir de las 4 ruedas (4xN).
%   Usa la pseudoinversa (mínimos cuadrados): con 4 ruedas y 3 GDL hay una
%   combinación de ruedas (w1-w2-w3+w4) que no produce movimiento y que en la
%   realidad sólo genera deslizamiento ("modo de lucha" entre ruedas).
nu = P.r * pinv(mecanum_J(P)) * w;
end
