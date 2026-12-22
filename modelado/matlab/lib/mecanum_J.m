function J = mecanum_J(P)
%MECANUM_J  Matriz cinemática (4x3) tal que  w = (1/r) * J * [vx; vy; wz].
L = P.lx + P.ly;
J = [1 -1 -L;
     1  1  L;
     1  1 -L;
     1 -1  L];
end
