function [u, duty] = driver_pwm(u_cmd, P, Vbus)
%DRIVER_PWM  Modelo del Motor Shield V2 (TB6612): PWM de 12 bits sobre el bus.
%   La tensión media aplicada es  u = duty*Vbus  con duty en [-1, 1]
%   cuantizado a 1/4095. Es la SATURACIÓN FÍSICA de tensión: |u| <= Vbus.
if nargin < 3, Vbus = P.Vbus; end
nmax = 2^P.pwmBits - 1;
duty = round(max(min(u_cmd/Vbus, 1), -1)*nmax)/nmax;
u = duty*Vbus;
end
