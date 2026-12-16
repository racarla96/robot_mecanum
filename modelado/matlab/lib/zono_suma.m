function Z = zono_suma(Z1, Z2)
%ZONO_SUMA  Suma de Minkowski (exacta): concatenar generadores.
Z.c = Z1.c + Z2.c; Z.G = [Z1.G Z2.G];
end
