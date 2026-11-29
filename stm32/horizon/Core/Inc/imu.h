#ifndef INC_IMU_H
#define INC_IMU_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx_hal.h"

/** 

*@brief An MPU‑6050 interface.

Pulls in type and function definitions from STM32; see above header.
**/

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} acceleration_raw;

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} gyro_raw;

typedef struct {
    acceleration_raw acc_raw;
    gyro_raw gyro_raw;
} imu_sample;


// function reads WHO_AM_I and returns an output byte if/when it returns HAL_OK, and 
//outputs the value to who_am_i
HAL_StatusTypeDef imu_read_who_am_i(I2C_HandleTypeDef *hi2c, uint8_t *who_am_i);


// Wakes up the IMU by clearing the SLEEP bit in PWR_MGMT_1
// Read-Modify-Write and verifies the bit is cleared
HAL_StatusTypeDef imu_wake_up(I2C_HandleTypeDef *hi2c, uint8_t *power_state);

// read raw IMU measurements; contingent on a large enough buffer size to store data in raw_data array
HAL_StatusTypeDef imu_read_raw(I2C_HandleTypeDef *hi2c, uint8_t *raw_data, size_t buffer_size);


bool imu_raw_combine(const uint8_t *raw_data, imu_sample *sample, size_t buffer_size);


HAL_StatusTypeDef imu_init(I2C_HandleTypeDef *hi2c);

HAL_StatusTypeDef imu_read_sample(I2C_HandleTypeDef *hi2c, imu_sample *sample);

#endif
