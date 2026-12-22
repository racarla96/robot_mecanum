function [nu, info] = ctrl_clf_cbf(pose, C)
%CTRL_CLF_CBF  Controlador por QP con CLF (estabilidad), CBF (seguridad) y saturación.
%
%   Variable de decisión: velocidad en el MUNDO v = [dX; dY; dth] y holgura d.
%   El robot holonómico, visto en el mundo, es un integrador:  p' = v.
%
%   (1) Saturación (octaedro de p02, en ejes del cuerpo):
%           A * Rb(th)' * v <= b
%   (2) CBF por obstáculo circular i, con h_i = |p - c_i|^2 - D_i^2 (D_i = radio
%       del obstáculo + radio del robot + margen). Conjunto seguro: h_i >= 0.
%           h_i' = 2 (p - c_i)' v_xy  >=  -alfa * h_i
%   (3) CLF (si C.modo = 'clf'), V = 1/2 e' W e con e = objetivo - pose:
%           V' = -e' W v  <=  -gamma V + d          (d >= 0: holgura)
%
%   Coste:
%     C.modo = 'filtro': min |v - v_nom|^2           (filtro de seguridad sobre un
%                                                     controlador nominal cualquiera)
%     C.modo = 'clf'   : min |v|^2 + p_d d^2         (CLF-CBF-QP: la estabilidad es
%                                                     "blanda", la seguridad "dura")
%
%   C: A, b, alfa, obs (struct con c 2x1 y R), rrob, margen, modo,
%      v_nom (filtro) | meta, W, gamma, p_d (clf)
%   Devuelve nu (velocidad del CUERPO) e info (h, V, d, v, flag).
th = pose(3); p = pose(1:2);
Rbt = blkdiag([cos(th) sin(th); -sin(th) cos(th)], 1);
nv = 3;
Ain = [C.A*Rbt zeros(size(C.A,1),1)];  bin = C.b;
% CBF
nob = numel(C.obs); h = zeros(nob,1);
for i = 1:nob
    D = C.obs(i).R + C.rrob + C.margen;
    h(i) = sum((p - C.obs(i).c).^2) - D^2;
    g = 2*(p - C.obs(i).c);
    Ain = [Ain; -g' 0 0]; bin = [bin; C.alfa*h(i)];
end
info.h = h; info.V = NaN; info.d = 0;
switch C.modo
    case 'filtro'
        H = blkdiag(eye(nv), 1); f = [-C.v_nom(:); 0];
        lb = [-inf(nv,1); 0]; ub = [inf(nv,1); 0];        % sin holgura
    case 'clf'
        e = C.meta(:) - pose(:); e(3) = wrap_pi(e(3));
        V = 0.5*e'*C.W*e; info.V = V;
        Ain = [Ain; -(C.W*e)' -1]; bin = [bin; -C.gamma*V];
        H = blkdiag(eye(nv), C.p_d); f = zeros(nv+1,1);
        lb = [-inf(nv,1); 0]; ub = inf(nv+1,1);
end
opts = optimset('Display', 'off');
[x, ~, flag] = quadprog(H, f, Ain, bin, [], [], lb, ub, [], opts);
if isempty(x) || flag <= 0
    x = zeros(nv+1,1);            % v = 0 siempre es factible si h >= 0 (ver p09)
end
v = x(1:nv); info.d = x(end); info.v = v; info.flag = flag;
nu = Rbt*v;
end
