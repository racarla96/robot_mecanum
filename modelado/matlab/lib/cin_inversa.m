function w = cin_inversa(nu, P)
%CIN_INVERSA  Velocidades de rueda [rad/s] (4xN) a partir de nu = [vx;vy;wz] (3xN).
w = mecanum_J(P) * nu / P.r;
end
