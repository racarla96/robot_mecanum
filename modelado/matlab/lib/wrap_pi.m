function a = wrap_pi(a)
%WRAP_PI  Lleva un ángulo a (-pi, pi].
a = mod(a + pi, 2*pi) - pi;
end
