// RTOS configuration 
#ifndef RTOS_CONFIG_H
#define RTOS_CONFIG_H

/* FreeRTOS configuration for AstroGuard */
#include "FreeRTOS.h"
#include "task.h"

/* Define system clock and tick rate */
#define configCPU_CLOCK_HZ          (168000000) // 168 MHz for STM32F4
#define configTICK_RATE_HZ          ((TickType_t)1000) // 1ms tick

/* Memory allocation settings */
#define configTOTAL_HEAP_SIZE       ((size_t)(20 * 1024)) // 20 KB heap
#define configMINIMAL_STACK_SIZE    ((unsigned short)128) // 128 words

/* Task priorities */
#define configMAX_PRIORITIES        (5)
#define SENSOR_TASK_PRIORITY         (tskIDLE_PRIORITY + 2)
#define MAIN_TASK_PRIORITY          (tskIDLE_PRIORITY + 1)

/* Enable preemption */
#define configUSE_PREEMPTION        1
#define configUSE_IDLE_HOOK         0
#define configUSE_TICK_HOOK         0

/* CPU usage optimization */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1

/* Stack overflow checking */
#define configCHECK_FOR_STACK_OVERFLOW 2

/* Define maximum task name length */
#define configMAX_TASK_NAME_LEN     (16)

/* Include required FreeRTOS features */
#define configUSE_16_BIT_TICKS      0
#define configUSE_MUTEXES           1
#define configUSE_RECURSIVE_MUTEXES 0
#define configUSE_COUNTING_SEMAPHORES 1

#endif /* RTOS_CONFIG_H */