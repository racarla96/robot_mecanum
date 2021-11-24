load('step_stairs_response.mat')

figure;
plot(tvec/1000, in_V, ".-");
hold on
plot(tvec/1000, out_vel, ".-");
title("Input Output Response");
xlabel("V [0 - 12]");
ylabel("Y (rad/s)");