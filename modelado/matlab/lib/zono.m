function Z = zono(c, G)
%ZONO  Crea un zonotopo  Z = { c + G*xi : |xi_j| <= 1 }.
%   Un zonotopo es la imagen lineal de un hipercubo. Son cerrados frente a
%   aplicaciones lineales (A*Z) y suma de Minkowski (Z1 + Z2), las dos
%   operaciones que necesita el análisis de alcanzabilidad de sistemas lineales:
%       R_{k+1} = A R_k  (+)  B U  (+)  W
Z.c = c(:); Z.G = G;
end
