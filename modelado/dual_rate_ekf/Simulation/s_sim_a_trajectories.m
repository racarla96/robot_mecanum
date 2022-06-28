% Trajectories
% Trajectory Default
Traj_ref = [0 0; 0 1; 1 1; 1 0; 0 0]; % Square 1 m
SIM_simulation_time = 10; % segundos 

Traj_id = 1;
if Traj_id == 1 % Trajectories - Lissajous    
   SIM_simulation_time = 200; % segundos 
   s_TrajectoryGeneration_Lissajous
end