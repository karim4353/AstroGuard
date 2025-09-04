#include "navigation.h"
#include "fault_detection.h"
#include <stdio.h>

/* Test framework placeholder (e.g., Unity or custom) */
#define TEST_ASSERT(condition) if (!(condition)) { printf("Test failed: %s\n", #condition); return 1; }
#define TEST_PASS() printf("Test passed\n"); return 0;

/* Test case: Trajectory planning with normal context */
int test_trajectory_normal(void) {
    nav_state_t state = {
        .position_x = 0.0f, .position_y = 0.0f, .position_z = 0.0f,
        .velocity_x = 0.0f, .velocity_y = 0.0f, .velocity_z = 0.0f,
        .roll = 0.0f, .pitch = 0.0f, .yaw = 0.0f,
        .status = 0
    };
    float target_position[3] = {10.0f, 10.0f, 10.0f};
    float control_output[3] = {0.0f, 0.0f, 0.0f};
    context_data_t context = { .space_weather_factor = 0.0f, .debris_risk = 0.0f, .status = 0 };

    trajectory_init();
    trajectory_plan(&state, target_position, control_output, &context);

    TEST_ASSERT(control_output[0] > 0.0f && control_output[0] <= 1.0f);
    TEST_ASSERT(control_output[1] > 0.0f && control_output[1] <= 1.0f);
    TEST_ASSERT(control_output[2] > 0.0f && control_output[2] <= 1.0f);
    TEST_ASSERT(state.status == 0);
    TEST_PASS();
}

/* Test case: Trajectory planning with high space weather */
int test_trajectory_space_weather(void) {
    nav_state_t state = {
        .position_x = 0.0f, .position_y = 0.0f, .position_z = 0.0f,
        .velocity_x = 0.0f, .velocity_y = 0.0f, .velocity_z = 0.0f,
        .roll = 0.0f, .pitch = 0.0f, .yaw = 0.0f,
        .status = 0
    };
    float target_position[3] = {10.0f, 10.0f, 10.0f};
    float control_output[3] = {0.0f, 0.0f, 0.0f};
    context_data_t context = { .space_weather_factor = 0.7f, .debris_risk = 0.0f, .status = 0 };

    trajectory_init();
    trajectory_plan(&state, target_position, control_output, &context);

    TEST_ASSERT(control_output[0] > 0.0f && control_output[0] <= 0.8f); // Reduced gain
    TEST_ASSERT(control_output[1] > 0.0f && control_output[1] <= 0.8f);
    TEST_ASSERT(control_output[2] > 0.0f && control_output[2] <= 0.8f);
    TEST_ASSERT(state.status == 0);
    TEST_PASS();
}

/* Test case: Trajectory planning with debris risk */
int test_trajectory_debris_risk(void) {
    nav_state_t state = {
        .position_x = 0.0f, .position_y = 0.0f, .position_z = 0.0f,
        .velocity_x = 0.0f, .velocity_y = 0.0f, .velocity_z = 0.0f,
        .roll = 0.0f, .pitch = 0.0f, .yaw = 0.0f,
        .status = 0
    };
    float target_position[3] = {10.0f, 10.0f, 10.0f};
    float control_output[3] = {0.0f, 0.0f, 0.0f};
    context_data_t context = { .space_weather_factor = 0.0f, .debris_risk = 0.5f, .status = 0 };

    trajectory_init();
    trajectory_plan(&state, target_position, control_output, &context);

    TEST_ASSERT(control_output[0] > 0.0f && control_output[0] <= 0.7f); // Reduced gain
    TEST_ASSERT(control_output[1] > 0.0f && control_output[1] <= 0.7f);
    TEST_ASSERT(control_output[2] > 0.0f && control_output[2] <= 0.7f);
    TEST_ASSERT(state.status == 0);
    TEST_PASS();
}

/* Run all trajectory tests */
int run_trajectory_tests(void) {
    printf("Running trajectory planning tests...\n");
    int result = 0;
    result |= test_trajectory_normal();
    result |= test_trajectory_space_weather();
    result |= test_trajectory_debris_risk();
    return result;
}