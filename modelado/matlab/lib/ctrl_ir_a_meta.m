function [nu, info] = ctrl_ir_a_meta(pose, meta, K, A, b)
%CTRL_IR_A_META  Controlador nominal de Lyapunov "ir a la meta" con escalado al octaedro.
%   v = K e (mundo), e = meta - pose; luego se lleva al cuerpo y, si no cabe en
%   el octaedro {A nu <= b}, se escala conservando la dirección.
e = meta(:) - pose(:); e(3) = wrap_pi(e(3));
v = K*e; th = pose(3);
nu = [[cos(th) sin(th); -sin(th) cos(th)]*v(1:2); v(3)];
nu = escalar_en_poliedro(nu, A, b);
info.V = 0.5*(e'*e); info.v = [[cos(th) -sin(th); sin(th) cos(th)]*nu(1:2); nu(3)];
end
