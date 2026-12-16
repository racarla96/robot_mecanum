function R = rotz2(th)
%ROTZ2  Matriz de rotación 2D (cuerpo -> mundo).
R = [cos(th) -sin(th); sin(th) cos(th)];
end
