% Robot Simulation Parameters
Robot_wheel_x_offset = 150; % mm
Robot_wheel_y_offset = 102.5; % mm
Robot_wheel_z_offset = 2; % mm
Robot_mm_to_m = 0.001;

Robot_wheel_radius = 0.05; % m

Robot_L = 0.15; % m
Robot_W = 0.15; % m

% Motor Parameters
s_sim_robot_z_motor_params

% Simscape Wheel Contact Parameters
s_sim_robot_z_roller_contact_params


Robot_Controller_VW_Ts = 0.1;
Robot_Controller_VW_SAT = 0.5;
Robot_Controller_vx_p = 0.3;
Robot_Controller_vx_i = 1.2;
Robot_Controller_vy_p = 0.3;
Robot_Controller_vy_i = 1.2;
Robot_Controller_wo_p = 0.5;
Robot_Controller_wo_i = 0.5;

Robot_Controller_VW_Ts = 0.1;
Robot_Controller_x_p = 0.25;
Robot_Controller_x_i = 0;
Robot_Controller_y_p = 0.5;
Robot_Controller_y_i = 0;
Robot_Controller_o_p = 0.4;
Robot_Controller_o_i = 0;