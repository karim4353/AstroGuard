% run_simulation.m
% MATLAB script to run control loop simulations for AstroGuard

% Clear workspace
clear all;
close all;
clc;

% Load Simulink model
model = 'control_loop';
load_system(model);

% Define simulation parameters
sim_time = 10; % Simulation time in seconds
dt = 0.1; % Time step in seconds

% Set input parameters
target_position = [10, 10, 10]; % Target position (meters)
initial_state = struct(...
    'position_x', 0.0, ...
    'position_y', 0.0, ...
    'position_z', 0.0, ...
    'velocity_x', 0.0, ...
    'velocity_y', 0.0, ...
    'velocity_z', 0.0, ...
    'roll', 0.0, ...
    'pitch', 0.0, ...
    'yaw', 0.0, ...
    'status', 0);
anomaly = struct('anomaly_score', 0.0, 'is_anomaly', 0);

% Configure Simulink model
set_param(model, 'StopTime', num2str(sim_time));
set_param([model '/Target Position'], 'Value', mat2str(target_position));
set_param([model '/Navigation State'], 'Value', 'initial_state');
set_param([model '/Anomaly Data'], 'Value', 'anomaly');

% Run simulation (normal conditions)
sim_out = sim(model);

% Extract results
control_output = sim_out.get('yout').Values.Data;
time = sim_out.get('tout');

% Plot results
figure;
plot(time, control_output(:,1), 'b', 'DisplayName', 'X Control');
hold on;
plot(time, control_output(:,2), 'r', 'DisplayName', 'Y Control');
plot(time, control_output(:,3), 'g', 'DisplayName', 'Z Control');
title('Control Loop Output (Normal Conditions)');
xlabel('Time (s)');
ylabel('Control Output');
legend;
grid on;

% Simulate with anomaly
anomaly.is_anomaly = 1;
anomaly.anomaly_score = 0.9;
set_param([model '/Anomaly Data'], 'Value', 'anomaly');
sim_out_anomaly = sim(model);

% Extract and plot anomaly results
control_output_anomaly = sim_out_anomaly.get('yout').Values.Data;
figure;
plot(time, control_output_anomaly(:,1), 'b', 'DisplayName', 'X Control (Anomaly)');
hold on;
plot(time, control_output_anomaly(:,2), 'r', 'DisplayName', 'Y Control (Anomaly)');
plot(time, control_output_anomaly(:,3), 'g', 'DisplayName', 'Z Control (Anomaly)');
title('Control Loop Output (Anomaly Conditions)');
xlabel('Time (s)');
ylabel('Control Output');
legend;
grid on;

% Validate results
assert(max(abs(control_output_anomaly)) <= 0.5, 'Anomaly control output exceeds cautious limit');
disp('Simulation completed successfully.');