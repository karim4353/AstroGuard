#include "fault_detection.h"
#include "sensors.h"
#include "navigation.h"
// #include "tflite_model.h" // Placeholder for TensorFlow Lite model header
#include <tensorflow/lite/micro/all_ops_resolver.h>
#include <tensorflow/lite/micro/micro_error_reporter.h>
#include <tensorflow/lite/micro/micro_interpreter.h>
#include <tensorflow/lite/schema/schema_generated.h>
#include <stdint.h>

/* TensorFlow Lite model data (generated from ml/models/anomaly_detector.tflite) */
extern const unsigned char anomaly_detector_tflite[];
extern const int anomaly_detector_tflite_len;

/* TensorFlow Lite interpreter and buffers */
static tflite::MicroErrorReporter micro_error_reporter;
static tflite::AllOpsResolver resolver;
static uint8_t tensor_arena[16 * 1024]; // 16 KB arena for TensorFlow Lite
static tflite::MicroInterpreter *interpreter = nullptr;

/* Initialize anomaly detection */
void anomaly_detection_init(void) {
    /* Set up TensorFlow Lite interpreter */
    const tflite::Model* model = tflite::GetModel(anomaly_detector_tflite);
    if (model->version() != TFLITE_SCHEMA_VERSION) {
        // Handle schema mismatch (placeholder)
        return;
    }

    static tflite::MicroInterpreter static_interpreter(
        model, resolver, tensor_arena, sizeof(tensor_arena), &micro_error_reporter);
    interpreter = &static_interpreter;

    /* Allocate tensors */
    if (interpreter->AllocateTensors() != kTfLiteOk) {
        // Handle allocation failure (placeholder)
        return;
    }
}

/* Run anomaly detection on sensor data */
void anomaly_detection_run(const imu_data_t *imu, const gps_data_t *gps, anomaly_result_t *result) {
    if (!interpreter) {
        result->is_anomaly = 1;
        result->anomaly_score = 1.0f; // Indicate error
        return;
    }

    /* Prepare input tensor */
    float* input = interpreter->input(0)->data.f;
    input[0] = imu->accel_x;
    input[1] = imu->accel_y;
    input[2] = imu->accel_z;
    input[3] = imu->gyro_x;
    input[4] = imu->gyro_y;
    input[5] = imu->gyro_z;
    input[6] = gps->latitude;
    input[7] = gps->longitude;
    input[8] = gps->altitude;

    /* Run inference */
    if (interpreter->Invoke() != kTfLiteOk) {
        result->is_anomaly = 1;
        result->anomaly_score = 1.0f; // Indicate error
        return;
    }

    /* Get output */
    result->anomaly_score = interpreter->output(0)->data.f[0];
    result->is_anomaly = result->anomaly_score > 0.5f ? 1 : 0;
}