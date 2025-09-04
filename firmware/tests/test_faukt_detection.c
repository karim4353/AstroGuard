#include "fault_detection.h"
#include <stdio.h>

/* Test framework placeholder (e.g., Unity or custom) */
#define TEST_ASSERT(condition) if (!(condition)) { printf("Test failed: %s\n", #condition); return 1; }
#define TEST_PASS() printf("Test passed\n"); return 0;

/* Test case: Anomaly detection normal */
int test_anomaly_normal(void) {
    imu_data_t imu = { .status = 0 };
    gps_data_t gps = { .status = 0 };
    anomaly_result_t result;

    anomaly_detection_run(&imu, &gps, &result);

    TEST_ASSERT(result.is_anomaly == 0);
    TEST_PASS();
}

/* Test case: Fault recovery */
int test_recovery(void) {
    anomaly_result_t anomaly = { .is_anomaly = 1 };
    nav_state_t state = { .status = 0 };

    fault_recovery_handle(&anomaly, &state);

    TEST_ASSERT(state.status == 0);
    TEST_PASS();
}

/* Run all fault detection tests */
int run_fault_detection_tests(void) {
    int result = 0;
    result |= test_anomaly_normal();
    result |= test_recovery();
    return result;
}