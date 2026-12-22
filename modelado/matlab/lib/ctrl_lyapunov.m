function [nu, info] = ctrl_lyapunov(pose, pr, dpr, C)
%CTRL_LYAPUNOV  Seguimiento de trayectoria para robot holónomo basado en Lyapunov.
%
%   Error en ejes del robot:  e = R(th)'*(p_r - p)  (2x1),   e_th = th_r - th
%   Ley de control:           nu = ff + fb
%       ff = [R(th)'*dp_r ; dth_r]        (prealimentación de la referencia)
%       fb = K*[e; e_th],  K = diag(kx, ky, kth) > 0
%   Dinámica del error (cinemática ideal, nu aplicado tal cual):
%       e'   = -wz*S*e - fb_xy,   S = [0 -1; 1 0]  (antisimétrica)
%       e_th'= -fb_th
%   Función de Lyapunov  V = 1/2 (e'e + e_th^2):
%       V' = -e'*S*e*wz - [e;e_th]'*K*[e;e_th] = -[e;e_th]'*K*[e;e_th] < 0
%   porque e'*S*e = 0. => estabilidad exponencial global (sin saturación).
%
%   SATURACIÓN. C.modo:
%   'ingenuo'    : nu = ff + fb; la saturación la aplica después la capa de
%                  ruedas (recorte o escalado). La prueba de Lyapunov deja de valer.
%   'presupuesto': se reparte el poliedro admisible Omega = {A nu <= b}:
%                  ff se escala para caber en rho*Omega y fb en (1-rho)*Omega,
%                  ambos CONSERVANDO SU DIRECCIÓN. Por convexidad nu cabe en
%                  Omega y nunca satura. Como fb_esc = alfa(e)*K*e con alfa > 0,
%                  V' = -alfa(e) [e;e_th]'*K*[e;e_th] < 0  -> la prueba sigue
%                  valiendo CON entradas acotadas (si ff no se ha tenido que escalar).
th = pose(3);
Rt = [cos(th) sin(th); -sin(th) cos(th)];
e  = Rt*(pr(1:2) - pose(1:2));
eth = wrap_pi(pr(3) - th);
ff = [Rt*dpr(1:2); dpr(3)];
fb = C.K*[e; eth];
info.e = [e; eth]; info.alfa_ff = 1; info.alfa_fb = 1;
switch C.modo
    case 'ingenuo'
        nu = ff + fb;
    case 'presupuesto'
        [ff, info.alfa_ff] = escalar_en_poliedro(ff, C.A, C.rho*C.b);
        [fb, info.alfa_fb] = escalar_en_poliedro(fb, C.A, (1-C.rho)*C.b);
        nu = ff + fb;
    otherwise
        error('modo desconocido');
end
info.V = 0.5*(info.e'*info.e);
end
