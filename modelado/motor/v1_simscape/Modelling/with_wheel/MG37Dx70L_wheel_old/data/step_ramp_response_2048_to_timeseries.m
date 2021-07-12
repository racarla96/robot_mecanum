load('step_ramp_response_2048.mat')

tvec_s = tvec/1000; % miliseconds to seconds
in_U_ts = timeseries(in_U, tvec_s);
in_V_ts = timeseries(in_V, tvec_s);
out_pos_ts = timeseries(out_pos, tvec_s);
out_vel_ts = timeseries(out_vel, tvec_s);

