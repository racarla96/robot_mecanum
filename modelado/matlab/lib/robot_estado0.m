function x = robot_estado0(pose, nu, P)
%ROBOT_ESTADO0  Estado inicial coherente (ruedas ligadas al cuerpo, corrientes nulas).
if nargin < 1 || isempty(pose), pose = [0;0;0]; end
if nargin < 2 || isempty(nu),   nu   = [0;0;0]; end
x = [pose(:); nu(:); cin_inversa(nu(:), P); zeros(4,1)];
end
