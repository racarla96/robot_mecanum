function R = trayectoria_ocho(t, A, Tper, th_amp)
%TRAYECTORIA_OCHO  Ocho (lemniscata de Gerono) con orientación independiente.
%   x = A sin(W t),  y = (A/2) sin(2 W t),  th = th_amp sin(W t),   W = 2 pi/Tper
%   El robot es holónomo: la orientación NO tiene por qué seguir la tangente.
%   Devuelve R.p (3xN: x, y, th), R.dp (derivadas, mundo) y R.nu (velocidad
%   del cuerpo de referencia = R(th)' * dp).
W = 2*pi/Tper; t = t(:)';
R.t  = t;
R.p  = [A*sin(W*t); A/2*sin(2*W*t); th_amp*sin(W*t)];
R.dp = [A*W*cos(W*t); A*W*cos(2*W*t); th_amp*W*cos(W*t)];
R.ddp= [-A*W^2*sin(W*t); -2*A*W^2*sin(2*W*t); -th_amp*W^2*sin(W*t)];
th = R.p(3,:);
R.nu = [ cos(th).*R.dp(1,:) + sin(th).*R.dp(2,:);
        -sin(th).*R.dp(1,:) + cos(th).*R.dp(2,:);
         R.dp(3,:)];
end
