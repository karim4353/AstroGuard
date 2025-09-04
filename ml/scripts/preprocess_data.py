# Data preprocessing 
import pandas as pd
import numpy as np
from sklearn.preprocessing import StandardScaler
import os

def load_telemetry_data(telemetry_dir):
    """Load telemetry data from CSV files in the specified directory."""
    telemetry_files = [f for f in os.listdir(telemetry_dir) if f.endswith('.csv')]
    data_frames = []
    
    for file in telemetry_files:
        df = pd.read_csv(os.path.join(telemetry_dir, file))
        data_frames.append(df)
    
    return pd.concat(data_frames, ignore_index=True)

def load_simulation_data(simulation_dir):
    """Load simulation data from CSV files in the specified directory."""
    simulation_files = [f for f in os.listdir(simulation_dir) if f.endswith('.csv')]
    data_frames = []
    
    for file in simulation_files:
        df = pd.read_csv(os.path.join(simulation_dir, file))
        data_frames.append(df)
    
    return pd.concat(data_frames, ignore_index=True)

def preprocess_data(telemetry_dir, simulation_dir, output_path):
    """Preprocess telemetry and simulation data for ML training."""
    # Load data
    telemetry_data = load_telemetry_data(telemetry_dir)
    simulation_data = load_simulation_data(simulation_dir)
    
    # Combine datasets
    data = pd.concat([telemetry_data, simulation_data], ignore_index=True)
    
    # Select relevant features (example: IMU and GPS data)
    features = ['accel_x', 'accel_y', 'accel_z', 'gyro_x', 'gyro_y', 'gyro_z',
                'latitude', 'longitude', 'altitude']
    data = data[features].dropna()
    
    # Normalize features
    scaler = StandardScaler()
    normalized_data = scaler.fit_transform(data)
    
    # Save preprocessed data
    output_df = pd.DataFrame(normalized_data, columns=features)
    output_df.to_csv(output_path, index=False)
    
    # Save scaler for later use in inference
    np.save(os.path.join(os.path.dirname(output_path), 'scaler_mean.npy'), scaler.mean_)
    np.save(os.path.join(os.path.dirname(output_path), 'scaler_scale.npy'), scaler.scale_)
    
    return output_df

if __name__ == "__main__":
    telemetry_dir = "ml/data/telemetry"
    simulation_dir = "ml/data/simulations"
    output_path = "ml/data/preprocessed_data.csv"
    
    preprocessed_data = preprocess_data(telemetry_dir, simulation_dir, output_path)
    print(f"Preprocessed data saved to {output_path}")
    print(preprocessed_data.head())