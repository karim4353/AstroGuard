// Fault detection headers 
#ifndef FAULT_DETECTION_H
#define FAULT_DETECTION_H

#include "sensors.h"
#include "navigation.h"
#include <stdint.h>

/* Anomaly detection result structure */
typedef struct {
    float anomaly_score; // Probability of anomaly (0.0 to 1.0)
    uint8_t is_anomaly; // 1 if anomaly detected, 0 otherwise
} anomaly_result_t;

/* Function prototypes for fault detection and recovery */
void anomaly_detection_init(void);
void anomaly_detection_run(const imu_data_t *imu, const gps_data_t *gps, anomaly_result_t *result);
void fault_recovery_init(void);
void fault_recovery_handle(const anomaly_result_t *anomaly, nav_state_t *state);

#endif /* FAULT_DETECTION_H */