function [lo, hi] = zono_caja(Z)
%ZONO_CAJA  Caja envolvente (exacta) del zonotopo: c +- sum|G|.
d = sum(abs(Z.G),2); lo = Z.c - d; hi = Z.c + d;
end
