import pandas as pd
import numpy as np
import os
from datetime import datetime

def generate_imu_data(n_samples, anomaly_prob=0.05):
    """Generate synthetic IMU data with normal and anomalous conditions."""
    np.random.seed(42)
    data = {
        'timestamp': [datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f') for _ in range(n_samples)],
        'accel_x': np.random.normal(0.0, 0.1, n_samples),  # Normal: ~0 m/s^2, small noise
        'accel_y': np.random.normal(0.0, 0.1, n_samples),
        'accel_z': np.random.normal(9.81, 0.1, n_samples),  # Gravity-like for spacecraft in orbit
        'gyro_x': np.random.normal(0.0, 0.01, n_samples),   # Small angular rates
        'gyro_y': np.random.normal(0.0, 0.01, n_samples),
        'gyro_z': np.random.normal(0.0, 0.01, n_samples),
        'status': np.zeros(n_samples, dtype=int)
    }

    # Introduce anomalies (e.g., extreme acceleration or gyro values)
    anomaly_indices = np.random.choice(n_samples, size=int(n_samples * anomaly_prob), replace=False)
    for idx in anomaly_indices:
        data['accel_x'][idx] = np.random.uniform(100, 1000)  # Extreme acceleration
        data['accel_y'][idx] = np.random.uniform(100, 1000)
        data['accel_z'][idx] = np.random.uniform(100, 1000)
        data['gyro_x'][idx] = np.random.uniform(10, 100)
        data['gyro_y'][idx] = np.random.uniform(10, 100)
        data['gyro_z'][idx] = np.random.uniform(10, 100)
        data['status'][idx] = 1  # Mark as anomalous

    return pd.DataFrame(data)

def generate_gps_data(n_samples, anomaly_prob=0.05):
    """Generate synthetic GPS data with normal and anomalous conditions."""
    np.random.seed(42)
    # Simulate a simple orbital trajectory (e.g., Low Earth Orbit)
    t = np.linspace(0, 2 * np.pi, n_samples)  # Time for one orbit
    data = {
        'timestamp': [datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f') for _ in range(n_samples)],
        'latitude': 37.7749 + np.sin(t) * 0.1,  # Small orbital variation
        'longitude': -122.4194 + np.cos(t) * 0.1,
        'altitude': 400000 + np.random.normal(0, 1000, n_samples),  # ~400 km LEO
        'satellites': np.random.randint(4, 12, n_samples),  # Typical satellite count
        'status': np.zeros(n_samples, dtype=int)
    }

    # Introduce anomalies (e.g., no satellites or invalid coordinates)
    anomaly_indices = np.random.choice(n_samples, size=int(n_samples * anomaly_prob), replace=False)
    for idx in anomaly_indices:
        data['latitude'][idx] = 0.0
        data['longitude'][idx] = 0.0
        data['altitude'][idx] = 0.0
        data['satellites'][idx] = 0
        data['status'][idx] = 1  # Mark as anomalous

    return pd.DataFrame(data)

def generate_data(telemetry_dir, simulation_dir, n_samples=1000):
    """Generate telemetry and simulation data and save to CSV files."""
    # Ensure output directories exist
    os.makedirs(telemetry_dir, exist_ok=True)
    os.makedirs(simulation_dir, exist_ok=True)

    # Generate telemetry data (realistic with higher noise)
    telemetry_imu = generate_imu_data(n_samples, anomaly_prob=0.05)
    telemetry_gps = generate_gps_data(n_samples, anomaly_prob=0.05)
    telemetry_imu.to_csv(os.path.join(telemetry_dir, 'imu_data.csv'), index=False)
    telemetry_gps.to_csv(os.path.join(telemetry_dir, 'gps_data.csv'), index=False)

    # Generate simulation data (cleaner, ideal conditions)
    simulation_imu = generate_imu_data(n_samples, anomaly_prob=0.02)  # Fewer anomalies
    simulation_gps = generate_gps_data(n_samples, anomaly_prob=0.02)
    simulation_imu.to_csv(os.path.join(simulation_dir, 'imu_data.csv'), index=False)
    simulation_gps.to_csv(os.path.join(simulation_dir, 'gps_data.csv'), index=False)

    print(f"Generated {n_samples} samples of telemetry data in {telemetry_dir}")
    print(f"Generated {n_samples} samples of simulation data in {simulation_dir}")

if __name__ == "__main__":
    telemetry_dir = "ml/data/telemetry"
    simulation_dir = "ml/data/simulations"
    generate_data(telemetry_dir, simulation_dir, n_samples=1000)