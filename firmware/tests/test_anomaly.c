#include "fault_detection.h"
#include "sensors.h"
#include "navigation.h"
#include <stdio.h>

/* Test framework placeholder (e.g., Unity or custom) */
#define TEST_ASSERT(condition) if (!(condition)) { printf("Test failed: %s\n", #condition); return 1; }
#define TEST_PASS() printf("Test passed\n"); return 0;

/* Test case: Anomaly detection with normal data */
int test_anomaly_detection_normal(void) {
    imu_data_t imu = {
        .accel_x = 0.0f, .accel_y = 0.0f, .accel_z = 9.81f,
        .gyro_x = 0.0f, .gyro_y = 0.0f, .gyro_z = 0.0f,
        .status = 0
    };
    gps_data_t gps = {
        .latitude = 37.7749f, .longitude = -122.4194f, .altitude = 100.0f,
        .satellites = 4, .status = 0
    };
    anomaly_result_t result;

    anomaly_detection_init();
    anomaly_detection_run(&imu, &gps, &result);

    TEST_ASSERT(result.is_anomaly == 0);
    TEST_ASSERT(result.anomaly_score >= 0.0f && result.anomaly_score <= 1.0f);
    TEST_PASS();
}

/* Test case: Anomaly detection with invalid data */
int test_anomaly_detection_invalid(void) {
    imu_data_t imu = {
        .accel_x = 1000.0f, .accel_y = 1000.0f, .accel_z = 1000.0f, // Extreme values
        .gyro_x = 0.0f, .gyro_y = 0.0f, .gyro_z = 0.0f,
        .status = 1
    };
    gps_data_t gps = {
        .latitude = 0.0f, .longitude = 0.0f, .altitude = 0.0f,
        .satellites = 0, .status = 1
    };
    anomaly_result_t result;

    anomaly_detection_init();
    anomaly_detection_run(&imu, &gps, &result);

    TEST_ASSERT(result.is_anomaly == 1);
    TEST_ASSERT(result.anomaly_score > 0.5f);
    TEST_PASS();
}

/* Test case: Fault recovery on anomaly */
int test_fault_recovery(void) {
    anomaly_result_t anomaly = { .anomaly_score = 0.9f, .is_anomaly = 1 };
    nav_state_t state = { .status = 0 };

    fault_recovery_init();
    fault_recovery_handle(&anomaly, &state);

    TEST_ASSERT(state.status == 0); // Recovery should maintain valid state
    TEST_PASS();
}

/* Run all anomaly detection and recovery tests */
int run_anomaly_tests(void) {
    printf("Running anomaly detection and recovery tests...\n");
    int result = 0;
    result |= test_anomaly_detection_normal();
    result |= test_anomaly_detection_invalid();
    result |= test_fault_recovery();
    return result;
}