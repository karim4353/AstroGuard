// Tests for sensor fusion 
#include "navigation.h"
#include "sensors.h"
#include <stdio.h>
#include <math.h>

/* Test framework placeholder (e.g., Unity or custom) */
#define TEST_ASSERT(condition) if (!(condition)) { printf("Test failed: %s\n", #condition); return 1; }
#define TEST_PASS() printf("Test passed\n"); return 0;

/* Test case: Sensor fusion with valid IMU and GPS data */
int test_sensor_fusion_valid_data(void) {
    imu_data_t imu = {
        .accel_x = 0.0f, .accel_y = 0.0f, .accel_z = 9.81f,
        .gyro_x = 0.0f, .gyro_y = 0.0f, .gyro_z = 0.0f,
        .status = 0
    };
    gps_data_t gps = {
        .latitude = 37.7749f, .longitude = -122.4194f, .altitude = 100.0f,
        .satellites = 4, .status = 0
    };
    nav_state_t state;

    sensor_fusion_init();
    sensor_fusion_update(&imu, &gps, &state);

    /* Check if state is reasonable - NOW IN METERS, NOT DEGREES! */
    TEST_ASSERT(state.status == 0);
    
    // Position should be close to zero (relative to reference point)
    // Since this is the first update, position should be near the ENU origin
    TEST_ASSERT(fabs(state.position_x) < 100.0f); // East position in meters
    TEST_ASSERT(fabs(state.position_y) < 100.0f); // North position in meters
    
    // Altitude should be close to GPS altitude (both in meters)
    TEST_ASSERT(fabs(state.position_z - gps.altitude) < 10.0f);
    
    // Velocity should reflect IMU integration
    TEST_ASSERT(fabs(state.velocity_z - 9.81f * 0.1f) < 0.1f); // Velocity from acceleration
    
    TEST_PASS();
}

/* Test case: Sensor fusion with invalid GPS data */
int test_sensor_fusion_invalid_gps(void) {
    imu_data_t imu = {
        .accel_x = 0.0f, .accel_y = 0.0f, .accel_z = 9.81f,
        .gyro_x = 0.0f, .gyro_y = 0.0f, .gyro_z = 0.0f,
        .status = 0
    };
    gps_data_t gps = {
        .latitude = 0.0f, .longitude = 0.0f, .altitude = 0.0f,
        .satellites = 0, .status = 1 // Invalid GPS
    };
    nav_state_t state;

    sensor_fusion_init();
    sensor_fusion_update(&imu, &gps, &state);

    /* Check if state relies on IMU only */
    TEST_ASSERT(state.status == 1); // Error due to invalid GPS
    
    // Position should drift based on IMU only (no GPS correction)
    TEST_ASSERT(fabs(state.position_z - 0.5f * 9.81f * 0.1f * 0.1f) < 0.1f); // s = 0.5*a*t²
    
    TEST_PASS();
}

/* Run all sensor fusion tests */
int run_sensor_fusion_tests(void) {
    printf("Running sensor fusion tests...\n");
    int result = 0;
    result |= test_sensor_fusion_valid_data();
    result |= test_sensor_fusion_invalid_gps();
    return result;
}

int main(void) {
    return run_sensor_fusion_tests();
}