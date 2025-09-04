// Navigation-related headers 
#ifndef NAVIGATION_H
#define NAVIGATION_H

#include "sensors.h"
#include <stdint.h>

/* Navigation state structure */
typedef struct {
    float position_x; // Position in X (meters)
    float position_y; // Position in Y (meters)
    float position_z; // Position in Z (meters)
    float velocity_x; // Velocity in X (m/s)
    float velocity_y; // Velocity in Y (m/s)
    float velocity_z; // Velocity in Z (m/s)
    float roll;       // Roll angle (degrees)
    float pitch;      // Pitch angle (degrees)
    float yaw;        // Yaw angle (degrees)
    uint8_t status;   // Navigation status (0 = OK, 1 = Error)
} nav_state_t;

/* Function prototypes for navigation functions */
void sensor_fusion_init(void);
void sensor_fusion_update(const imu_data_t *imu, const gps_data_t *gps, nav_state_t *state);
void trajectory_init(void);
void trajectory_plan(nav_state_t *current_state, float *target_position, float *control_output);

#endif /* NAVIGATION_H */