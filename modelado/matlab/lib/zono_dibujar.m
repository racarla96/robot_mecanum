function h = zono_dibujar(Z, dims, varargin)
%ZONO_DIBUJAR  Dibuja la proyección 2D de un zonotopo.
if nargin < 2 || isempty(dims), dims = [1 2]; end
V = zono_vertices2d(Z, dims);
h = patch(V(1,:), V(2,:), 'b', 'FaceAlpha', 0.15, varargin{:});
end
