function Z = zono_map(A, Z)
%ZONO_MAP  Imagen lineal A*Z (exacta).
Z.c = A*Z.c; Z.G = A*Z.G;
end
