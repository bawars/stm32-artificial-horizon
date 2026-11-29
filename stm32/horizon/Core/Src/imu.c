#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"
#include "imu.h"
#include "bitops/bitops.h"

/* Device addressing & timing */
#define IMU_I2C_ADDR_7BIT          0x68U
#define IMU_I2C_ADDR_8BIT          (IMU_I2C_ADDR_7BIT << 1)
#define IMU_WHO_AM_I_EXPECTED      0x68U
#define IMU_I2C_TIMEOUT_MS         10U

/* Register map */
#define IMU_REG_WHO_AM_I           0x75U
#define IMU_REG_PWR_MGMT_1         0x6BU
#define IMU_PWR_MGMT_1_SLEEP_MASK  (1U << 6U)

#define IMU_REG_ACCEL_XOUT_H       0x3BU
#define IMU_REG_ACCEL_YOUT_H       0x3DU
#define IMU_REG_ACCEL_ZOUT_H       0x3FU
#define IMU_REG_GYRO_XOUT_H        0x43U
#define IMU_REG_GYRO_YOUT_H        0x45U
#define IMU_REG_GYRO_ZOUT_H        0x47U

#define IMU_RAW_NUM_BYTES          14U
#define RAW_IDX(reg)               ((size_t)((reg) - IMU_REG_ACCEL_XOUT_H))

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

HAL_StatusTypeDef imu_wake_up(I2C_HandleTypeDef *hi2c, uint8_t *power_state)
{
    if (hi2c == NULL || power_state == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t rx_byte = 0;
    uint8_t tx_byte = 0;

    /* Read current PWR_MGMT_1 register */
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

    /* Clear SLEEP bit and write back */
    tx_byte = (uint8_t)(rx_byte & ~IMU_PWR_MGMT_1_SLEEP_MASK);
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

    /* Readback verification */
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

HAL_StatusTypeDef imu_read_raw(I2C_HandleTypeDef *hi2c, uint8_t *raw_data, size_t buffer_size)
{
    if (hi2c == NULL || raw_data == NULL || buffer_size < IMU_RAW_NUM_BYTES)
    {
        return HAL_ERROR;
    }

    return HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_ACCEL_XOUT_H,
        I2C_MEMADD_SIZE_8BIT,
        raw_data,
        IMU_RAW_NUM_BYTES,
        IMU_I2C_TIMEOUT_MS
    );
}

bool imu_raw_combine(const uint8_t *raw_data, imu_sample *sample, size_t buffer_size)
{
    if (raw_data == NULL || sample == NULL || buffer_size < IMU_RAW_NUM_BYTES)
    {
        return false;
    }

    sample->acc_raw.x  = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_ACCEL_XOUT_H)], raw_data[RAW_IDX(IMU_REG_ACCEL_XOUT_H) + 1U]);
    sample->acc_raw.y  = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_ACCEL_YOUT_H)], raw_data[RAW_IDX(IMU_REG_ACCEL_YOUT_H) + 1U]);
    sample->acc_raw.z  = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_ACCEL_ZOUT_H)], raw_data[RAW_IDX(IMU_REG_ACCEL_ZOUT_H) + 1U]);

    sample->gyro_raw.x = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_GYRO_XOUT_H)],  raw_data[RAW_IDX(IMU_REG_GYRO_XOUT_H) + 1U]);
    sample->gyro_raw.y = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_GYRO_YOUT_H)],  raw_data[RAW_IDX(IMU_REG_GYRO_YOUT_H) + 1U]);
    sample->gyro_raw.z = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_GYRO_ZOUT_H)],  raw_data[RAW_IDX(IMU_REG_GYRO_ZOUT_H) + 1U]);

    return true;
}

#define IMU_REG_GYRO_CONFIG   0x1BU
#define IMU_FS_SEL_MASK       (3U << 3U) /* Bits [4:3] */
#define IMU_FS_SEL_500DPS     (1U << 3U) /* FS_SEL = 01 (+/-500 deg/s) */

#define IMU_REG_ACCEL_CONFIG  0x1CU
#define IMU_AFS_SEL_MASK      (3U << 3U) /* Bits [4:3] */
#define IMU_AFS_SEL_4G        (1U << 3U) /* AFS_SEL = 01 (+/-4g) */

HAL_StatusTypeDef imu_set_accel_range(I2C_HandleTypeDef *hi2c)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t rx_byte = 0;

    /* Read current ACCEL_CONFIG register */
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_ACCEL_CONFIG,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    /* Clear AFS_SEL bits [4:3], then insert +/-4g setting */
    uint8_t tx_byte = (uint8_t)((rx_byte & ~IMU_AFS_SEL_MASK) | IMU_AFS_SEL_4G);

    status = HAL_I2C_Mem_Write(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_ACCEL_CONFIG,
        I2C_MEMADD_SIZE_8BIT,
        &tx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    /* Readback verification */
    status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_ACCEL_CONFIG,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    if ((rx_byte & IMU_AFS_SEL_MASK) != IMU_AFS_SEL_4G)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef imu_set_gyro_range(I2C_HandleTypeDef *hi2c)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t rx_byte = 0;

    /* Read current GYRO_CONFIG register */
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_GYRO_CONFIG,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    /* Clear FS_SEL bits [4:3], then insert +/-500 deg/s setting */
    uint8_t tx_byte = (uint8_t)((rx_byte & ~IMU_FS_SEL_MASK) | IMU_FS_SEL_500DPS);

    status = HAL_I2C_Mem_Write(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_GYRO_CONFIG,
        I2C_MEMADD_SIZE_8BIT,
        &tx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    /* Readback verification */
    status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        IMU_REG_GYRO_CONFIG,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    if ((rx_byte & IMU_FS_SEL_MASK) != IMU_FS_SEL_500DPS)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef imu_init(I2C_HandleTypeDef *hi2c)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t who_am_i = 0;
    HAL_StatusTypeDef status = imu_read_who_am_i(hi2c, &who_am_i);
    if (status != HAL_OK)
    {
        return status;
    }

    if (who_am_i != IMU_WHO_AM_I_EXPECTED)
    {
        return HAL_ERROR;
    }

    uint8_t power_state = 0;
    status = imu_wake_up(hi2c, &power_state);
    if (status != HAL_OK)
    {
        return status;
    }

    status = imu_set_accel_range(hi2c);
    if (status != HAL_OK)
    {
        return status;
    }

    status = imu_set_gyro_range(hi2c);
    if (status != HAL_OK)
    {
        return status;
    }

    return HAL_OK;
}

HAL_StatusTypeDef imu_read_sample(I2C_HandleTypeDef *hi2c, imu_sample *sample)
{
    if (hi2c == NULL || sample == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t raw_data[IMU_RAW_NUM_BYTES] = {0};
    HAL_StatusTypeDef status = imu_read_raw(hi2c, raw_data, sizeof(raw_data));
    if (status != HAL_OK)
    {
        return status;
    }

    imu_sample decoded = {0};
    if (!imu_raw_combine(raw_data, &decoded, sizeof(raw_data)))
    {
        return HAL_ERROR;
    }

    *sample = decoded;

    return HAL_OK;
}

