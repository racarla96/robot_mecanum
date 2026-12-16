addpath(strcat(pwd,'\data'))
id = 1
if id == 1
    Texp = 16;
    load('step_ramp_response_2048_ts.mat')
elseif id == 2
    Texp = 11;
    load('step_ramp_response_4096_ts.mat')
elseif id == 3
    Texp = 331;
    load('step_stairs_response_ts.mat')
else
    Texp = 824;
    load('io_response_ts.mat')
end


