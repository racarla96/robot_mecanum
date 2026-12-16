function [nu, sol] = ctrl_mpc(z0, Zr, Vr, v_prev, C)
%CTRL_MPC  MPC lineal (QP) para seguimiento con robot holónomo.
%
%   Modelo de predicción (pose en el mundo, entrada = velocidades en el mundo):
%       z_{k+1} = z_k + Tm*v_k,      z = [X; Y; th],  v = [dX; dY; dth]
%   Es LINEAL. La no linealidad está en las restricciones: la velocidad del
%   cuerpo es nu_k = Rb(th_k)'*v_k y debe cumplir el poliedro de saturación
%       A*Rb(th_k)'*v_k <= b      (octaedro de ruedas, ver p02)
%   Se evalúa Rb con la orientación de la referencia th_r,k (MPC lineal
%   variante en el tiempo, LTV). Además se limita la aceleración:
%       |v_k - v_{k-1}| <= amax*Tm.
%
%   Coste:  sum ||z_k - z_r,k||_Q^2 + ||v_k - v_r,k||_R^2 + ||v_k - v_{k-1}||_S^2
%   Zr: 3xN (k = 1..N), Vr: 3xN (k = 0..N-1), v_prev: 3x1
N = C.N; Tm = C.Tm; n = 3;
I3 = eye(n);
Gam = Tm*kron(tril(ones(N)), I3);                 % Z = 1*z0 + Gam*V
Dm  = kron(eye(N) - diag(ones(N-1,1),-1), I3);    % diferencias v_k - v_{k-1}
d0  = [v_prev; zeros(n*(N-1),1)];
Qb  = kron(eye(N), C.Q);  Qb(end-n+1:end, end-n+1:end) = C.Qf;
Rb  = kron(eye(N), C.R);
Sb  = kron(eye(N), C.S);
Z0  = repmat(z0, N, 1);
H = Gam'*Qb*Gam + Rb + Dm'*Sb*Dm;  H = (H + H')/2;
f = Gam'*Qb*(Z0 - Zr(:)) - Rb*Vr(:) - Dm'*Sb*d0;

% Restricciones de saturación cinemática (LTV con th de la referencia)
na = size(C.A,1);
Ain = zeros(na*N, n*N); bin = repmat(C.b, N, 1);
for k = 1:N
    th = Zr(3, max(k-1,1));
    Rbt = blkdiag([cos(th) sin(th); -sin(th) cos(th)], 1);
    Ain((k-1)*na+(1:na), (k-1)*n+(1:n)) = C.A*Rbt;
end
% Aceleración
if isfield(C, 'amax') && ~isempty(C.amax)
    amx = repmat(C.amax(:)*Tm, N, 1);
    Ain = [Ain; Dm; -Dm];  bin = [bin; amx + d0; amx - d0];
end
opts = optimset('Display', 'off');
[V, ~, flag] = quadprog(H, f, Ain, bin, [], [], [], [], [], opts);
if isempty(V) || flag <= 0
    % Sin solución (p.ej. aceleración incompatible): se relaja la aceleración
    nb = na*N;
    [V, ~, flag] = quadprog(H, f, Ain(1:nb,:), bin(1:nb), [], [], [], [], [], opts);
end
V = reshape(V, n, N);
sol.V = V; sol.Z = reshape(Z0 + Gam*V(:), n, N); sol.flag = flag;
th = z0(3);
nu = [[cos(th) sin(th); -sin(th) cos(th)]*V(1:2,1); V(3,1)];
end
