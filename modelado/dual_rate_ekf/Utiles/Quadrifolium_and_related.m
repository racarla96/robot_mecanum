close all;

% f = @(alfa) cos(alfa);
% f = @(alfa) sin(alfa).*cos(alfa);
% f = @(alfa) sin(2*alfa).*cos(2*alfa);
f = @(alfa) sqrt(abs(cos(2*alfa)));

p = 0.6;

theta = 0:0.01:2*pi;
rho = f(theta);

theta_p = p*2*pi;
rho_p = f(theta_p);

figure;
polarplot(theta, rho)
hold on;
polarplot(theta_p, rho_p, 'o')

X = rho .* cos(theta);
Y = rho .* sin(theta);
X_p = rho_p .* cos(theta_p);
Y_p = rho_p .* sin(theta_p);

figure;
plot(X, Y);
hold on;
plot(X_p, Y_p, 'o');

% Animation
