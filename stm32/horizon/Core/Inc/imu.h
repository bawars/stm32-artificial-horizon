#ifndef INC_IMU_H
#define INC_IMU_H

#include "stm32f4xx_hal.h"

typedef struct {
    float x;
    float y;
    float z;
} imu_vec3;

typedef struct {
    imu_vec3 acc_g;
    imu_vec3 gyro_dps;
} imu_sample;

// Verifies the sensor ID, wakes the IMU, and sets ranges (+/-4g, +/-500 deg/s).
// Returns HAL_OK only if every step and readback check succeeds.
HAL_StatusTypeDef imu_init(I2C_HandleTypeDef *hi2c);

// Reads a 6-axis sample into *sample in g and deg/s.
// On failure, returns a HAL error and leaves *sample unchanged.
HAL_StatusTypeDef imu_read_sample(I2C_HandleTypeDef *hi2c, imu_sample *sample);

#endif