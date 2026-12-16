function dibujar_robot(pose, P, col)
%DIBUJAR_ROBOT  Dibuja el contorno del robot y una flecha hacia delante.
if nargin < 3, col = 'k'; end
a = P.lx + 0.04; b = P.ly + 0.03;
c = [a a -a -a a; b -b -b b b];
R = rotz2(pose(3)); c = R*c + pose(1:2);
f = R*[0 a; 0 0] + pose(1:2);
plot(c(1,:), c(2,:), col, f(1,:), f(2,:), col, 'LineWidth', 1);
end
