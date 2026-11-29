#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "imu.h"

#define IMU_I2C_ADDR_7BIT 0x68U
#define IMU_I2C_ADDR_8BIT (IMU_I2C_ADDR_7BIT << 1)
#define IMU_REG_WHO_AM_I 0x75U
#define IMU_I2C_TIMEOUT_MS 10U

HAL_StatusTypeDef imu_read_who_am_i(I2C_HandleTypeDef *hi2c, uint8_t *who_am_i)
{
    if (hi2c == NULL || who_am_i == NULL)
    {
        return HAL_ERROR;
    }
    
    uint8_t rx_byte = 0;

    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        hi2c, 
        IMU_I2C_ADDR_8BIT, 
        IMU_REG_WHO_AM_I,
        I2C_MEMADD_SIZE_8BIT, 
        &rx_byte, 
        1, 
        IMU_I2C_TIMEOUT_MS
    );
    
    if (status == HAL_OK)
    {
        *who_am_i = rx_byte;
    }

    return status;
}

#define IMU_REG_PWR_MGMT_1         0x6BU
#define IMU_PWR_MGMT_1_SLEEP_MASK  (1U << 6U)

HAL_StatusTypeDef imu_wake_up(I2C_HandleTypeDef *hi2c, uint8_t *power_state)
{   
    /*Check for null ptrs*/
    if (hi2c == NULL || power_state == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t rx_byte = 0;
    uint8_t tx_byte = 0;

    /* Read register value */
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_PWR_MGMT_1,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }
    
    /* Apply bitmask and create byte for transmission */
    tx_byte = (uint8_t)(rx_byte & ~IMU_PWR_MGMT_1_SLEEP_MASK);

    /* Write tx_byte */
    status = HAL_I2C_Mem_Write(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_PWR_MGMT_1,
        I2C_MEMADD_SIZE_8BIT,
        &tx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    /* Readback verification; inspect internal register change */
    status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_PWR_MGMT_1,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }



    if ((rx_byte & IMU_PWR_MGMT_1_SLEEP_MASK) != 0U)
    {
        return HAL_ERROR;
    }

    *power_state = rx_byte;
    
    return HAL_OK;
}

#define ACCEL_XOUT_H_REG 0x3BU
#define NUM_BYTES 14U

HAL_StatusTypeDef imu_read_raw(I2C_HandleTypeDef *hi2c, uint8_t *raw_data, size_t buffer_size)
{

    /*Check for null ptrs*/
    if (hi2c == NULL || raw_data == NULL || buffer_size < NUM_BYTES)    // check buffer_size can hold all data
    {
        return HAL_ERROR;
    }

    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        ACCEL_XOUT_H_REG,
        I2C_MEMADD_SIZE_8BIT,
        raw_data,
        NUM_BYTES,
        IMU_I2C_TIMEOUT_MS
    );

    return status;

}