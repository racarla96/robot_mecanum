function S = sim_cin_ctrl(pose0, ctrl, Tf, Ts)
%SIM_CIN_CTRL  Simulación cinemática a Ts de un controlador nu = ctrl(pose) -> [nu, info].
%   El cuerpo obedece exactamente a nu (modelo cinemático de p01). Registra la
%   pose, nu y los campos h, V, d de info si existen.
N = round(Tf/Ts); x = pose0(:);
S.t = (0:N-1)*Ts; S.pose = nan(3,N); S.nu = nan(3,N); S.h = []; S.V = nan(1,N); S.d = nan(1,N);
for k = 1:N
    [nu, info] = ctrl(x);
    S.pose(:,k) = x; S.nu(:,k) = nu;
    if isfield(info,'h'), S.h(:,k) = info.h; end
    if isfield(info,'V'), S.V(k) = info.V; end
    if isfield(info,'d'), S.d(k) = info.d; end
    th = x(3) + nu(3)*Ts/2;
    x = x + Ts*[cos(th)*nu(1) - sin(th)*nu(2); sin(th)*nu(1) + cos(th)*nu(2); nu(3)];
end
end
