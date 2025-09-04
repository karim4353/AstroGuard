// Task scheduling with FreeRTOS/Zephyr 
#include "FreeRTOS.h"
#include "task.h"
#include "sensors.h"
#include "navigation.h"
#include "fault_detection.h"
#include <stdio.h>

/* Task priorities */
#define IMU_TASK_PRIORITY        (tskIDLE_PRIORITY + 3) // High priority
#define GPS_TASK_PRIORITY        (tskIDLE_PRIORITY + 2) // Medium priority
#define ANOMALY_TASK_PRIORITY    (tskIDLE_PRIORITY + 2) // Medium priority
#define TRAJECTORY_TASK_PRIORITY (tskIDLE_PRIORITY + 1) // Low priority

/* Resource state to track CPU load */
static uint8_t high_load = 0;

/* Task to read IMU data */
static void imu_task(void *pvParameters) {
    imu_data_t imu_data;
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        imu_read(&imu_data);
        if (imu_data.status == 0) {
            /* Placeholder: Log or process IMU data */
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(100)); // Run every 100ms
    }
}

/* Task to read GPS data */
static void gps_task(void *pvParameters) {
    gps_data_t gps_data;
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        if (!high_load) { // Skip GPS during high load
            gps_read(&gps_data);
            if (gps_data.status == 0) {
                /* Placeholder: Log or process GPS data */
            }
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000)); // Run every 1s
    }
}

/* Task for anomaly detection */
static void anomaly_task(void *pvParameters) {
    imu_data_t imu_data;
    gps_data_t gps_data;
    anomaly_result_t anomaly_result;
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        imu_read(&imu_data);
        gps_read(&gps_data);
        anomaly_detection_run(&imu_data, &gps_data, &anomaly_result);
        if (anomaly_result.is_anomaly) {
            high_load = 1; // Increase priority for critical tasks
        } else {
            high_load = 0; // Reset load state
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(200)); // Run every 200ms
    }
}

/* Task for trajectory planning */
static void trajectory_task(void *pvParameters) {
    nav_state_t state;
    float target_position[3] = {10.0f, 10.0f, 10.0f}; // Example target
    float control_output[3];
    context_data_t context = { .space_weather_factor = 0.0f, .debris_risk = 0.0f, .status = 0 };
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        if (!high_load) { // Defer during high load
            sensor_fusion_update(&imu_data, &gps_data, &state);
            trajectory_plan(&state, target_position, control_output, &context);
            /* Placeholder: Apply control outputs */
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500)); // Run every 500ms
    }
}

/* Initialize sensor and navigation tasks */
void sensor_tasks_init(void) {
    xTaskCreate(imu_task, "IMU_Task", configMINIMAL_STACK_SIZE, NULL, IMU_TASK_PRIORITY, NULL);
    xTaskCreate(gps_task, "GPS_Task", configMINIMAL_STACK_SIZE, NULL, GPS_TASK_PRIORITY, NULL);
    xTaskCreate(anomaly_task, "Anomaly_Task", configMINIMAL_STACK_SIZE, NULL, ANOMALY_TASK_PRIORITY, NULL);
    xTaskCreate(trajectory_task, "Trajectory_Task", configMINIMAL_STACK_SIZE, NULL, TRAJECTORY_TASK_PRIORITY, NULL);
}