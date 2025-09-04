// Main entry point for firmware 
#include "FreeRTOS.h"
#include "task.h"
#include "sensors.h"
#include "rtos/config.h"

/* Main task */
static void main_task(void *pvParameters) {
    /* Placeholder: Main task for initialization and monitoring */
    for (;;) {
        /* Monitor system status or perform low-priority tasks */
        vTaskDelay(pdMS_TO_TICKS(1000)); // Run every 1s
    }
}

/* Entry point */
int main(void) {
    /* Initialize sensors */
    imu_init();
    gps_init();

    /* Initialize sensor tasks */
    sensor_tasks_init();

    /* Start FreeRTOS scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    for (;;);
    return 0;
}