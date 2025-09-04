# AstroGuard System Architecture

## Overview
AstroGuard is an adaptive, fault-tolerant autonomous navigation firmware for spacecraft, designed to operate in real-time across all flight phases. It integrates sensor fusion, anomaly detection, self-healing control loops, and context-aware navigation.

## Sprint 1: Core Firmware Setup and Sensor Integration
- **Components**:
  - FreeRTOS for task scheduling and real-time operation.
  - IMU and GPS drivers for raw sensor data acquisition.
  - Build and flash scripts for compilation and deployment.
- **Status**: Complete, with functional sensor data collection.

## Sprint 2: Sensor Fusion and Navigation Basics
- **Components**:
  - Sensor fusion using a simplified Kalman filter to combine IMU and GPS data.
  - Basic trajectory planning with proportional control for nominal flight paths.
- **Status**: Complete, with fused navigation state and trajectory planning.

## Sprint 3: Machine Learning Model Development
- **Components**:
  - Python-based ML pipeline for training a lightweight anomaly detection model.
  - Preprocessing scripts and Jupyter notebooks for data preparation and model evaluation.
  - TensorFlow Lite model (`anomaly_detector.tflite`) for embedded inference.
- **Status**: Complete, with a trained model ready for integration.

## Sprint 4: Anomaly Detection and Fault Recovery
- **Components**:
  - Integration of TensorFlow Lite for real-time anomaly detection in sensor data.
  - Fault recovery mechanisms to switch to backup sensors and adjust control modes.
- **Status**: Complete, with anomaly handling and recovery logic.

## Sprint 5: Self-Healing Control Loops
- **Components**:
  - PID-based control loops that dynamically adjust gains based on anomaly detection.
  - Simulink models and generated code for control loop design and verification.
- **Status**: Complete, with self-healing control stability.

## Sprint 6: Context-Aware Navigation and Resource Optimization
### Context-Aware Navigation
- **Purpose**: Adjusts trajectory planning proactively based on real-time environmental data (e.g., space weather, orbital debris).
- **Implementation**:
  - **File**: `firmware/src/navigation/trajectory.c` (updated with `context_data_t` for environmental factors; reduces control gains for high-risk scenarios).
  - **Approach**: Incorporates external data (e.g., space weather factor, debris risk) to modify proportional gains, ensuring safe navigation.
  - **Simulation**: `simulation/models/navigation_dynamics.slx` models dynamics with disturbances for environmental factors, allowing validation of adjustments.
  - **Data Flow**:
    - External context data is fed into the trajectory planner.
    - Gains are scaled down for high space weather (>0.5) or debris risk (>0.3) to prioritize safety.
  - **Status**: Complete, with proactive trajectory adjustments.

### Resource Optimization
- **Purpose**: Optimizes CPU and power usage by prioritizing critical tasks during high-load phases (e.g., anomalies).
- **Implementation**:
  - **File**: `firmware/src/rtos/tasks.c` (updated priorities: IMU high, anomaly detection medium; skips non-critical tasks like GPS during high load).
  - **Approach**: Uses a `high_load` flag triggered by anomalies to defer low-priority tasks, ensuring critical navigation continues.
  - **Status**: Complete, with dynamic task scheduling for resource efficiency.

## Future Sprints
- **Sprint 7**: Finalize testing, documentation, and CI/CD pipelines.