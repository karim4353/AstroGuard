# Navigation Module API

The navigation module provides functionality for sensor fusion and trajectory planning in the AstroGuard firmware. Below are the key interfaces and data structures defined in `firmware/include/navigation.h`.

## Data Structures

### `nav_state_t`
Represents the spacecraft's navigation state.

```c
typedef struct {
    float position_x; // Position in X (meters)
    float position_y; // Position in Y (meters)
    float position_z; // Position in Z (meters)
    float velocity_x; // Velocity in X (m/s)
    float velocity_y; // Velocity in Y (m/s)
    float velocity_z; // Velocity in Z (m/s)
    float roll;       // Roll angle (degrees)
    float pitch;      // Pitch angle (degrees)
    float yaw;        // Yaw angle (degrees)
    uint8_t status;   // Navigation status (0 = OK, 1 = Error)
} nav_state_t;
```

### `context_data_t`
Represents environmental context for trajectory planning.

```c
typedef struct {
    float space_weather_factor; // Solar activity impact (0.0 to 1.0)
    float debris_risk;         // Proximity to debris (0.0 to 1.0)
    uint8_t status;            // 0 = OK, 1 = Error
} context_data_t;
```

## Functions

### `void sensor_fusion_init(void)`
Initializes the sensor fusion module.

- **Parameters**: None
- **Returns**: None
- **Description**: Sets up the Kalman filter for combining IMU and GPS data.

### `void sensor_fusion_update(const imu_data_t *imu, const gps_data_t *gps, nav_state_t *state)`
Updates the navigation state with fused sensor data.

- **Parameters**:
  - `imu`: Pointer to IMU data (`imu_data_t`).
  - `gps`: Pointer to GPS data (`gps_data_t`).
  - `state`: Pointer to navigation state (`nav_state_t`) to be updated.
- **Returns**: None
- **Description**: Combines IMU and GPS data using a Kalman filter to update the navigation state.

### `void trajectory_init(void)`
Initializes the trajectory planner.

- **Parameters**: None
- **Returns**: None
- **Description**: Prepares the trajectory planner for operation.

### `void trajectory_plan(nav_state_t *current_state, float *target_position, float *control_output, const context_data_t *context)`
Plans a trajectory based on current state and context.

- **Parameters**:
  - `current_state`: Pointer to current navigation state (`nav_state_t`).
  - `target_position`: Array of 3 floats (X, Y, Z target position in meters).
  - `control_output`: Array of 3 floats to store control outputs (e.g., thrust commands).
  - `context`: Pointer to environmental context data (`context_data_t`).
- **Returns**: None
- **Description**: Computes control outputs for navigation, adjusting gains based on space weather and debris risks.

## Usage Example

```c
#include "navigation.h"

void example(void) {
    imu_data_t imu = { .status = 0 };
    gps_data_t gps = { .status = 0 };
    nav_state_t state;
    context_data_t context = { .space_weather_factor = 0.0f, .debris_risk = 0.0f, .status = 0 };
    float target[3] = {100.0f, 100.0f, 100.0f};
    float output[3];

    sensor_fusion_init();
    trajectory_init();
    sensor_fusion_update(&imu, &gps, &state);
    trajectory_plan(&state, target, output, &context);
}
```