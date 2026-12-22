function L = sim_lazo_cerrado(P, cfg)
%SIM_LAZO_CERRADO  Simulación de toda la cadena de control del robot a 40 Hz.
%
%   referencia -> [controlador de trayectoria] -> nu_cmd -> [cinemática inversa]
%   -> w_ref -> [saturación de ruedas] -> [PI de rueda x4] -> [PWM 12 bits]
%   -> [motores + chasis (+ deslizamiento)] -> [encoders] -> [odometría] --^
%
%   cfg.modelo       'cinematico' | 'sin_deslizamiento' | 'deslizamiento'
%   cfg.ctrl         'lyapunov' | 'mpc' | 'abierto' (sólo prealimentación)
%                    | 'funcion' (nu = cfg.fn(pose, t), p. ej. el QP de p09)
%   cfg.Cl, cfg.Cm   parámetros de cada controlador (ver ctrl_lyapunov/ctrl_mpc)
%   cfg.mpc_div      el MPC se ejecuta cada mpc_div periodos (Tm = mpc_div*Ts)
%   cfg.sat_ruedas   'recorte' | 'escalado' | 'ninguna'
%   cfg.wmax_ref     límite de velocidad de rueda en la referencia [rad/s]
%   cfg.ref          @(t) -> struct con p (3x1) y dp (3x1)
%   cfg.Tf           duración [s]
%   cfg.realim       'verdad' | 'odometria'
%   cfg.PI           ganancias del PI (pi_rueda_diseno)
%   cfg.pose0        pose inicial (3x1)
%   cfg.Preal        (opcional) parámetros de la PLANTA si difieren de los
%                    nominales P que usan los controladores (p.ej. Ke de cada motor)
%   cfg.escalado_tiempo  (sólo Lyapunov 'presupuesto') si la referencia no cabe en
%                    rho*Omega, en vez de perderla se ralentiza su reloj:
%                    tau' = alfa_ff. Se sigue el MISMO camino, más despacio.
Ts = P.Ts; N = round(cfg.Tf/Ts);
if ~isfield(cfg,'pose0'), cfg.pose0 = [0;0;0]; end
if ~isfield(cfg,'Vbus'), cfg.Vbus = P.Vbus; end
if ~isfield(cfg,'mpc_div'), cfg.mpc_div = 2; end
if ~isfield(cfg,'escalado_tiempo'), cfg.escalado_tiempo = false; end
tau = 0;  % reloj de la referencia
if isfield(cfg,'Preal'), Pp = cfg.Preal; else, Pp = P; end
x = robot_estado0(cfg.pose0, [0;0;0], P);
th_w = zeros(4,1); cnt = zeros(4,1); w_med = zeros(4,1);
pose_odo = cfg.pose0;
S.xi = zeros(4,1);
nu_cmd = zeros(3,1); v_prev = zeros(3,1);
Lg = @(n) nan(n, N);
L.t = (0:N-1)*Ts;
L.pose = Lg(3); L.pose_odo = Lg(3); L.pref = Lg(3); L.nu_cmd = Lg(3); L.nu = Lg(3);
L.w_ref = Lg(4); L.w = Lg(4); L.u = Lg(4); L.i = Lg(4); L.duty = Lg(4); L.e = Lg(3);
L.V = Lg(1); L.tau = Lg(1); L.ibat = Lg(1); L.alfa = Lg(2); L.desl = Lg(4);
J = mecanum_J(P);
for k = 1:N
    t = (k-1)*Ts;
    if ~cfg.escalado_tiempo, tau = t; end
    R = cfg.ref(tau);
    % ---- realimentación
    if strcmp(cfg.realim, 'odometria'), pose_fb = pose_odo; else, pose_fb = x(1:3); end
    % ---- controlador de trayectoria
    switch cfg.ctrl
        case 'lyapunov'
            [nu_cmd, il] = ctrl_lyapunov(pose_fb, R.p, R.dp, cfg.Cl);
            L.e(:,k) = il.e; L.V(k) = il.V; L.alfa(:,k) = [il.alfa_ff; il.alfa_fb];
            if cfg.escalado_tiempo, tau = tau + il.alfa_ff*Ts; end
        case 'mpc'
            if mod(k-1, cfg.mpc_div) == 0
                C = cfg.Cm; tk = t + (1:C.N)*C.Tm; Zr = zeros(3,C.N); Vr = Zr;
                for j = 1:C.N
                    Rj = cfg.ref(tk(j)); Zr(:,j) = Rj.p;
                    Rj0 = cfg.ref(tk(j)-C.Tm); Vr(:,j) = Rj0.dp;
                end
                z0 = pose_fb; z0(3) = R.p(3) - wrap_pi(R.p(3) - z0(3));  % ángulo continuo
                [nu_cmd, sol] = ctrl_mpc(z0, Zr, Vr, v_prev, C);
                v_prev = sol.V(:,1);
            end
            th = pose_fb(3); Rt = [cos(th) sin(th); -sin(th) cos(th)];
            L.e(:,k) = [Rt*(R.p(1:2)-pose_fb(1:2)); wrap_pi(R.p(3)-th)];
            L.V(k) = 0.5*sum(L.e(:,k).^2);
        case 'funcion'      % cualquier controlador: nu = cfg.fn(pose, t)
            nu_cmd = cfg.fn(pose_fb, t);
        case 'abierto'
            th = pose_fb(3);
            nu_cmd = [[cos(th) sin(th); -sin(th) cos(th)]*R.dp(1:2); R.dp(3)];
    end
    % ---- cinemática inversa + saturación de ruedas
    w_ref = cin_inversa(nu_cmd, P);
    if ~strcmp(cfg.sat_ruedas, 'ninguna')
        w_ref = saturar_ruedas(w_ref, cfg.wmax_ref, cfg.sat_ruedas);
    end
    % ---- planta
    if strcmp(cfg.modelo, 'cinematico')
        nu = cin_directa(w_ref, P);
        for s = 1:10        % integración de la pose con nu constante en el cuerpo
            th = x(3) + nu(3)*Ts/20;
            x(1:2) = x(1:2) + Ts/10*[cos(th) -sin(th); sin(th) cos(th)]*nu(1:2);
            x(3) = x(3) + Ts/10*nu(3);
        end
        x(4:6) = nu; x(7:10) = w_ref; u = zeros(4,1); duty = u;
        w_med = w_ref;
    else
        [u_cmd, S] = pi_rueda(w_ref, w_med, S, cfg.PI, P, cfg.Vbus);
        [u, duty] = driver_pwm(u_cmd, P, cfg.Vbus);
        w_old = x(7:10);
        x = robot_paso(x, u, Pp, cfg.modelo, Ts);
        th_w = th_w + Ts*(w_old + x(7:10))/2;
        [w_med, cnt] = encoder_medida(th_w, cnt, P);
    end
    % ---- odometría (cinemática directa de los encoders)
    nu_o = cin_directa(w_med, P);
    tho = pose_odo(3) + nu_o(3)*Ts/2;
    pose_odo = pose_odo + Ts*[cos(tho)*nu_o(1)-sin(tho)*nu_o(2); sin(tho)*nu_o(1)+cos(tho)*nu_o(2); nu_o(3)];
    % ---- registro
    L.tau(k) = tau;
    L.pose(:,k) = x(1:3); L.pose_odo(:,k) = pose_odo; L.pref(:,k) = R.p;
    L.nu_cmd(:,k) = nu_cmd; L.nu(:,k) = x(4:6); L.w_ref(:,k) = w_ref; L.w(:,k) = x(7:10);
    L.u(:,k) = u; L.i(:,k) = x(11:14); L.duty(:,k) = duty;
    L.ibat(k) = duty'*x(11:14);
    L.desl(:,k) = (J*x(4:6) - P.r*x(7:10))/sqrt(2);
end
L.cfg = cfg;
end
