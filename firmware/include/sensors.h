// Sensor-related headers 
#ifndef SENSORS_H
#define SENSORS_H

/* Sensor data structures and interfaces for AstroGuard */
#include <stdint.h>

/* IMU data structure */
typedef struct {
    float accel_x; // Acceleration in X-axis (m/s^2)
    float accel_y; // Acceleration in Y-axis (m/s^2)
    float accel_z; // Acceleration in Z-axis (m/s^2)
    float gyro_x;  // Angular velocity in X-axis (deg/s)
    float gyro_y;  // Angular velocity in Y-axis (deg/s)
    float gyro_z;  // Angular velocity in Z-axis (deg/s)
    uint8_t status; // Sensor status (0 = OK, 1 = Error)
} imu_data_t;

/* GPS data structure */
typedef struct {
    float latitude;  // Latitude in degrees
    float longitude; // Longitude in degrees
    float altitude;  // Altitude in meters
    uint8_t satellites; // Number of satellites in view
    uint8_t status;  // Sensor status (0 = OK, 1 = Error)
} gps_data_t;

/* Function prototypes for sensor drivers */
void imu_init(void);
void imu_read(imu_data_t *data);
void gps_init(void);
void gps_read(gps_data_t *data);

#endif /* SENSORS_H */