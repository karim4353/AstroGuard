#include "navigation.h"
#include <stdio.h>

/* Test framework placeholder (e.g., Unity or custom) */
#define TEST_ASSERT(condition) if (!(condition)) { printf("Test failed: %s\n", #condition); return 1; }
#define TEST_PASS() printf("Test passed\n"); return 0;

/* Test case: Sensor fusion with valid data */
int test_sensor_fusion_valid(void) {
    imu_data_t imu = { .accel_x = 0.0f, .accel_y = 0.0f, .accel_z = 9.81f, .status = 0 };
    gps_data_t gps = { .latitude = 37.7749f, .longitude = -122.4194f, .altitude = 100.0f, .status = 0 };
    nav_state_t state;

    sensor_fusion_init();
    sensor_fusion_update(&imu, &gps, &state);

    TEST_ASSERT(state.status == 0);
    TEST_ASSERT(fabs(state.position_z - gps.altitude) < 1.0f);
    TEST_PASS();
}

/* Test case: Trajectory planning basic */
int test_trajectory_basic(void) {
    nav_state_t state = { .position_x = 0.0f, .position_y = 0.0f, .position_z = 0.0f, .status = 0 };
    float target[3] = {10.0f, 10.0f, 10.0f};
    float output[3];
    context_data_t context = { .space_weather_factor = 0.0f, .debris_risk = 0.0f, .status = 0 };

    trajectory_plan(&state, target, output, &context);

    TEST_ASSERT(output[0] == 1.0f); // Capped at 1.0
    TEST_ASSERT(state.status == 0);
    TEST_PASS();
}

/* Run all navigation tests */
int run_navigation_tests(void) {
    int result = 0;
    result |= test_sensor_fusion_valid();
    result |= test_trajectory_basic();
    return result;
}