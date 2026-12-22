function Z = zono_reducir(Z, orden)
%ZONO_REDUCIR  Reducción de orden de Girard (sobreaproximación).
%   Mantiene los generadores más "largos" y encierra el resto en una caja.
%   orden = n.º máximo de generadores / dimensión.
n = size(Z.G,1); maxg = round(orden*n);
if size(Z.G,2) <= maxg, return; end
nrm = sum(abs(Z.G),1) - max(abs(Z.G),[],1);     % criterio de Girard (norma1 - norma inf)
[~, idx] = sort(nrm, 'descend');
keep = idx(1:maxg-n); red = idx(maxg-n+1:end);
Z.G = [Z.G(:,keep) diag(sum(abs(Z.G(:,red)),2))];
end
