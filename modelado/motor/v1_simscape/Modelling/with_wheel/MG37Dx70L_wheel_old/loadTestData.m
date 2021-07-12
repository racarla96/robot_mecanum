addpath(strcat(pwd,'\data'))
id = 1
if id == 1
    Texp = 6;
    step_ramp_response_4096_to_timeseries  
elseif id == 2
    Texp = 4;
    step_ramp_response_2048_to_timeseries
else
    Texp = 800;
    io_response_to_timeseries
end


