load('io_response.mat')

plot(in, out, ".");
title("Input Output Response");
xlabel("U [0 - 4095]");
ylabel("Y (rad/s)");

% plot(in(610:end), out(610:end), ".");
% title("Input Output Response");
% xlabel("U [0 - 4095]");
% ylabel("Y (rad/s)");