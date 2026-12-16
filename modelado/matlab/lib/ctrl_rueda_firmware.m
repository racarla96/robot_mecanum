function [u, S] = ctrl_rueda_firmware(w_ref, w_med, S, Vlim)
%CTRL_RUEDA_FIRMWARE  Controlador de rueda del firmware (lib/robot_core/wheel_controller.h).
%   u[k] = Ed(z) e[k] + Ad(z) u_sat[k-1]
%   Ed(z) = (0.1 - 0.06586 z^-1)/(1 - 0.9512 z^-1),  Ad(z) = 0.04877/(1 - 0.9512 z^-1)
%   Si no satura:  C(z) = Ed/(1 - Ad z^-1) = (0.1 - 0.06586 z^-1)/(1 - 0.99997 z^-1)
%   es decir, un PI en forma incremental con Kp = 0.06586 V/(rad/s) y
%   Ki*Ts = 0.03414 V/rad (Ki = 1.37 V/(rad s) a 40 Hz). Al realimentar la
%   salida YA SATURADA, el integrador no se carga: es un antiwindup implícito.
%   S: estructura con e1, y1 (bloque Ed), v1, z1 (bloque Ad), up (u_sat anterior), 4x1 cada uno.
e  = w_ref - w_med;
y  = 0.9512*S.y1 + 0.1*e - 0.06586*S.e1;     S.y1 = y; S.e1 = e;
z  = 0.9512*S.z1 + 0.04877*S.up;             S.z1 = z;
u  = min(max(y + z, -Vlim), Vlim);
S.up = u;
end
