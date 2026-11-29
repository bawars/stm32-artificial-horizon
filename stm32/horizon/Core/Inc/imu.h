#ifndef INC_IMU_H
#define INC_IMU_H

#include <stdint.h>
#include "stm32f4xx_hal.h"

/** 

*@brief An MPU‑6050 interface.

Pulls in type and function definitions from STM32; see above header.
**/


// function reads WHO_AM_I and returns an output byte if/when it returns HAL_OK, and 
//outputs the value to who_am_i
HAL_StatusTypeDef imu_read_who_am_i(I2C_HandleTypeDef *hi2c, uint8_t *who_am_i);


// Wakes up the IMU by clearing the SLEEP bit in PWR_MGMT_1
// Read-Modify-Write and verifies the bit is cleared
HAL_StatusTypeDef imu_wake_up(I2C_HandleTypeDef *hi2c, uint8_t *power_state);

// read raw IMU measurements; contingent on a large enough buffer size to store data in raw_data array
HAL_StatusTypeDef imu_read_raw(I2C_HandleTypeDef *hi2c, uint8_t *raw_data, size_t buffer_size);

#endif