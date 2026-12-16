%% Generador de Figuras de Lissajous
% https://es.wikipedia.org/wiki/Curva_de_Lissajous

% clc; 
% clear all;
% close all;

A     = 3; % Amplitud de la señal 1. Hará que la figura se estire horizontalmente.
B     = 3; % Amplitud de la señal 2. Hará que la figura se estire verticalmente.
Wx    = 1; % Frecuencia de la señal 1. Trazará más curvas horizontales.
Wy    = 2; % Frecuencia de la señal 2. Trazará más curvas verticales.
alpha = 0; % Desfase de la señal 1. rad
beta  = 0; % Desfase de la señal 2. rad
hoff  = 1.5; % Desplazamiento horizontal.
voff  = 0; % Desplazamiento vertical.

    Robot_init_x = hoff;
    Robot_init_y = voff;

t = 0:pi/8192:2*pi;
Nrefs = length(t);
x_ref = zeros(Nrefs,1);
y_ref = zeros(Nrefs,1);
for i=1:Nrefs
    x_ref(i)=(A*sin(Wx*t(i)+alpha)+hoff);
    y_ref(i)=(B*sin(Wy*t(i)+beta)+voff);
end

Traj_ref = [x_ref y_ref];

% f = figure;
% plot(x_ref,y_ref, 'k')
% grid on %Visualiza una cuadrícula en el fondo. Borra esta línea si quieres que no se vea la cuadrícula.
% 
% title('Lissajous Reference Trajectory')
% xlabel('X (m)')
% ylabel('Y (m)')
% ax = axis;
% ax(1) = ax(1) - 0.5;
% ax(2) = ax(2) + 0.5;
% ax(3) = ax(3) - 0.5;
% ax(4) = ax(4) + 0.5;
% axis(ax)

t = 0:pi/16:5*2*pi;
Nrefs = length(t);
x_ref = zeros(Nrefs,1);
y_ref = zeros(Nrefs,1);
for i=1:Nrefs
    x_ref(i)=(A*sin(Wx*t(i)+alpha)+hoff);
    y_ref(i)=(B*sin(Wy*t(i)+beta)+voff);
end

Traj_ref_via = [x_ref y_ref];

% hold on;
% plot(x_ref,y_ref , 'ko')
% legend('Reference','Via Points')
% exportgraphics(f, "Reference.png", 'Resolution', 600)