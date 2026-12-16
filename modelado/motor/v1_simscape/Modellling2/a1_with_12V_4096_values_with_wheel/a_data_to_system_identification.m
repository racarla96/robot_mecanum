load('step_stairs_response.mat')

tvec_t = tvec/1000; % miliseconds to seconds
Ts = 0;
for i=1:length(tvec_t)-1
    Ts = Ts + (tvec_t(i+1) - tvec_t(i));
end
Ts = Ts / (length(tvec_t)-1)
tvec_s = [0:Ts:Ts*(length(tvec_s)-1)];

response = iddata(out_vel, in_V, Ts)