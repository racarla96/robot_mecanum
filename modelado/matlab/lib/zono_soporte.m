function h = zono_soporte(Z, l)
%ZONO_SOPORTE  Función soporte h_Z(l) = max_{z in Z} l'*z = l'*c + sum|l'*G|.
h = l'*Z.c + sum(abs(l'*Z.G), 2);
end
