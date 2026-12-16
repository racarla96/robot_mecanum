load('io_response.mat')

figure;
plot(in_U, out_vel, ".");
title("Input Output Response");
xlabel("U [0 - 4096]");
ylabel("Y (rad/s)");

% figure;
% plot(in_V, out_vel, ".");
% title("Input Output Response");
% xlabel("V [0 - 12]");
% ylabel("Y (rad/s)");