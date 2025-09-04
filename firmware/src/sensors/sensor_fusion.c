#include "navigation.h"
#include "sensors.h"
#include <math.h>

/* Convert GPS to local ENU coordinates */
static void gps_to_enu(float lat, float lon, float alt, float ref_lat, float ref_lon, 
                      float *east, float *north, float *up) {
    const float R = 6378137.0f; // Earth radius in meters
    
    float dlat = lat - ref_lat;
    float dlon = lon - ref_lon;
    
    *north = dlat * (M_PI / 180.0f) * R;
    *east = dlon * (M_PI / 180.0f) * R * cosf(ref_lat * M_PI / 180.0f);
    *up = alt;
}

/* Kalman filter state for sensor fusion */
typedef struct {
    float x[6]; // State vector: [east, north, up, vel_east, vel_north, vel_up] in meters
    float P[6][6]; // Covariance matrix
    float Q[6][6]; // Process noise covariance
    float R[6][6]; // Measurement noise covariance
    float ref_lat; // Reference latitude for ENU conversion
    float ref_lon; // Reference longitude for ENU conversion
    uint8_t ref_initialized; // Flag indicating if reference is set
} kalman_state_t;

static kalman_state_t kf_state;

/* Initialize sensor fusion (Kalman filter) */
void sensor_fusion_init(void) {
    /* Initialize Kalman filter state */
    for (int i = 0; i < 6; i++) {
        kf_state.x[i] = 0.0f;
        for (int j = 0; j < 6; j++) {
            kf_state.P[i][j] = (i == j) ? 1.0f : 0.0f; // Diagonal covariance
            kf_state.Q[i][j] = (i == j) ? 0.01f : 0.0f; // Process noise
            kf_state.R[i][j] = (i == j) ? 0.1f : 0.0f; // Measurement noise
        }
    }
    kf_state.ref_initialized = 0;
}

/* Update sensor fusion with new IMU and GPS data */
/* Update sensor fusion with new IMU and GPS data */
void sensor_fusion_update(const imu_data_t *imu, const gps_data_t *gps, nav_state_t *state) {
    float dt = 0.1f;
    
    /* Set reference point from first valid GPS fix */
    if (gps->status == 0 && !kf_state.ref_initialized) {
        kf_state.ref_lat = gps->latitude;
        kf_state.ref_lon = gps->longitude;
        kf_state.ref_initialized = 1;
        
        // Also initialize the altitude state with the first GPS altitude
        kf_state.x[2] = gps->altitude;
    }
    
    /* Predict step */
    kf_state.x[3] += imu->accel_x * dt;
    kf_state.x[4] += imu->accel_y * dt;
    kf_state.x[5] += imu->accel_z * dt;
    kf_state.x[0] += kf_state.x[3] * dt;
    kf_state.x[1] += kf_state.x[4] * dt;
    kf_state.x[2] += kf_state.x[5] * dt;
    
    /* Update step (if GPS data is valid and reference is set) */
    if (gps->status == 0 && kf_state.ref_initialized) {
        float east, north, up;
        gps_to_enu(gps->latitude, gps->longitude, gps->altitude,
                  kf_state.ref_lat, kf_state.ref_lon, &east, &north, &up);
        
        float z[3] = {east, north, gps->altitude}; // Use raw altitude, not 'up' from ENU
        
        /* Simplified Kalman update */
        for (int i = 0; i < 3; i++) {
            kf_state.x[i] += 0.5f * (z[i] - kf_state.x[i]);
        }
    }
    
    /* Update navigation state */
    state->position_x = kf_state.x[0];
    state->position_y = kf_state.x[1];
    state->position_z = kf_state.x[2];
    state->velocity_x = kf_state.x[3];
    state->velocity_y = kf_state.x[4];
    state->velocity_z = kf_state.x[5];
    state->roll = imu->gyro_x * dt;
    state->pitch = imu->gyro_y * dt;
    state->yaw = imu->gyro_z * dt;
    state->status = (imu->status == 0 && gps->status == 0) ? 0 : 1;
}