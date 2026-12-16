function V = zono_vertices2d(Z, dims)
%ZONO_VERTICES2D  Vértices (2xM, ordenados) de la proyección 2D de un zonotopo.
if nargin < 2, dims = [1 2]; end
c = Z.c(dims); G = Z.G(dims,:);
G = G(:, any(abs(G) > 1e-12, 1));
if isempty(G), V = c; return; end
G(:, G(2,:) < 0 | (G(2,:)==0 & G(1,:)<0)) = -G(:, G(2,:) < 0 | (G(2,:)==0 & G(1,:)<0));
[~, idx] = sort(atan2(G(2,:), G(1,:))); G = G(:, idx);
p0 = c - sum(G,2);                          % vértice inferior
V = p0 + cumsum([zeros(2,1) 2*G 2*(-G)], 2);
V = V(:,1:end-1);
end
