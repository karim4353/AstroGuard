// Self-healing control loops 
#include "navigation.h"
#include "fault_detection.h"
#include "FreeRTOS.h"
#include <math.h>

/* Control loop parameters */
typedef struct {
    float kp; // Proportional gain
    float ki; // Integral gain
    float kd; // Derivative gain
    float error_integral[3]; // Integral error for PID control
    float last_error[3]; // Previous error for derivative term
} control_params_t;

static control_params_t params = {
    .kp = 0.1f, // Default proportional gain
    .ki = 0.01f, // Default integral gain
    .kd = 0.05f, // Default derivative gain
    .error_integral = {0.0f, 0.0f, 0.0f},
    .last_error = {0.0f, 0.0f, 0.0f}
};

/* Initialize control loop */
void control_loop_init(void) {
    /* Reset integral and last error */
    for (int i = 0; i < 3; i++) {
        params.error_integral[i] = 0.0f;
        params.last_error[i] = 0.0f;
    }
}

/* Run self-healing control loop */
void control_loop_run(const nav_state_t *state, const anomaly_result_t *anomaly, float *target_position, float *control_output) {
    float error[3];
    float dt = 0.1f; // Time step (100ms)

    /* Calculate position error */
    error[0] = target_position[0] - state->position_x;
    error[1] = target_position[1] - state->position_y;
    error[2] = target_position[2] - state->position_z;

    /* Adjust control parameters if anomaly detected */
    if (anomaly->is_anomaly) {
        params.kp = 0.05f; // Reduce gain for cautious control
        params.ki = 0.0f; // Disable integral term to avoid windup
        params.kd = 0.02f; // Reduce derivative gain
    } else {
        params.kp = 0.1f; // Restore default gains
        params.ki = 0.01f;
        params.kd = 0.05f;
    }

    /* PID control for each axis */
    for (int i = 0; i < 3; i++) {
        params.error_integral[i] += error[i] * dt; // Update integral
        float derivative = (error[i] - params.last_error[i]) / dt; // Calculate derivative
        control_output[i] = params.kp * error[i] + params.ki * params.error_integral[i] + params.kd * derivative;
        params.last_error[i] = error[i]; // Update last error

        /* Limit control output */
        if (control_output[i] > 1.0f) control_output[i] = 1.0f;
        if (control_output[i] < -1.0f) control_output[i] = -1.0f;
    }
}