load('io_response.mat')

% tt = tstamp(2:end)-tstamp(1:end-1);
% % histogram(tt)
% % mean(tt)
% % var(tt)
% 
% % Average
% N = 4096;
% in_idxs = 0:N-1;
% avg_in = zeros(1, N);
% n_in   = ones(1, N);
% 
% for i=1:length(in)
% idx = int32(in(i));
% if idx < 4096
%    idx = idx + 1;
%    avg_in(idx) = (n_in(idx) * avg_in(idx) + out(i)) / (n_in(idx) + 1);
%    n_in(idx) = n_in(idx) + 1;
% end
% end
% 
% plot(in_idxs, avg_in, ".");

plot(in, out, ".");
title("Input Output Response");
xlabel("U [0 - 4095]");
ylabel("Y (rad/s)");

% plot(in(610:end), out(610:end), ".");
% title("Input Output Response");
% xlabel("U [0 - 4095]");
% ylabel("Y (rad/s)");