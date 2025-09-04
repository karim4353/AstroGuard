# Model training script 
import pandas as pd
import numpy as np
import tensorflow as tf
from sklearn.model_selection import train_test_split

def train_anomaly_model(data_path, model_path, tflite_path):
    """Train a lightweight neural network for anomaly detection and export to TensorFlow Lite."""
    # Load preprocessed data
    data = pd.read_csv(data_path)
    
    # Features for anomaly detection
    features = ['accel_x', 'accel_y', 'accel_z', 'gyro_x', 'gyro_y', 'gyro_z', 
                'latitude', 'longitude', 'altitude']
    X = data[features].values
    
    # Simulate labels (0 = normal, 1 = anomaly) for demonstration
    # In practice, use labeled telemetry or simulation data
    np.random.seed(42)
    y = np.random.choice([0, 1], size=len(X), p=[0.95, 0.05])  # 5% anomalies
    
    # Split data
    X_train, X_val, y_train, y_val = train_test_split(X, y, test_size=0.2, random_state=42)
    
    # Define lightweight model
    model = tf.keras.Sequential([
        tf.keras.layers.Dense(16, activation='relu', input_shape=(len(features),)),
        tf.keras.layers.Dense(8, activation='relu'),
        tf.keras.layers.Dense(1, activation='sigmoid')
    ])
    
    # Compile model
    model.compile(optimizer='adam', loss='binary_crossentropy', metrics=['accuracy'])
    
    # Train model
    model.fit(X_train, y_train, validation_data=(X_val, y_val), epochs=10, batch_size=32, verbose=1)
    
    # Save model
    model.save(model_path)
    
    # Convert to TensorFlow Lite
    converter = tf.lite.TFLiteConverter.from_keras_model(model)
    converter.optimizations = [tf.lite.Optimize.DEFAULT]
    tflite_model = converter.convert()
    
    with open(tflite_path, 'wb') as f:
        f.write(tflite_model)
    
    print(f'Model saved to {model_path}')
    print(f'TensorFlow Lite model saved to {tflite_path}')

if __name__ == "__main__":
    data_path = "../data/preprocessed_data.csv"
    model_path = "../models/anomaly_detector.h5"
    tflite_path = "../models/anomaly_detector.tflite"
    
    train_anomaly_model(data_path, model_path, tflite_path)