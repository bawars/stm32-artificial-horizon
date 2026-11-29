#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"
#include "imu.h"
#include "bitops/bitops.h"

/* Device addressing & timing */
#define IMU_I2C_ADDR_7BIT          0x68U
#define IMU_I2C_ADDR_8BIT          (IMU_I2C_ADDR_7BIT << 1) /* left shifted IMU I2C address */
#define IMU_WHO_AM_I_EXPECTED      0x68U                    /* IMU device identifier */
#define IMU_I2C_TIMEOUT_MS         10U

/* Register map  */
#define IMU_REG_GYRO_CONFIG        0x1BU
#define IMU_REG_ACCEL_CONFIG       0x1CU

#define IMU_REG_ACCEL_XOUT_H       0x3BU
#define IMU_REG_ACCEL_YOUT_H       0x3DU
#define IMU_REG_ACCEL_ZOUT_H       0x3FU
#define IMU_REG_GYRO_XOUT_H        0x43U
#define IMU_REG_GYRO_YOUT_H        0x45U
#define IMU_REG_GYRO_ZOUT_H        0x47U

#define IMU_REG_PWR_MGMT_1         0x6BU    /* wake up / sleep */
#define IMU_REG_WHO_AM_I           0x75U    /* ping to get callback identification */

/* Bitmasks & settings */
#define IMU_FS_SEL_MASK            (3U << 3U) /* Bits [4:3] */
#define IMU_FS_SEL_500DPS          (1U << 3U) /* FS_SEL = 01 (+/-500 deg/s) */
#define IMU_GYRO_LSB_PER_DPS       65.5f      /* sensitivity for +/-500 deg/s */

#define IMU_AFS_SEL_MASK           (3U << 3U) /* Bits [4:3] */
#define IMU_AFS_SEL_4G             (1U << 3U) /* AFS_SEL = 01 (+/-4g) */
#define IMU_ACCEL_LSB_PER_G        8192.0f    /* sensitivity for +/-4g */

#define IMU_PWR_MGMT_1_SLEEP_MASK  (1U << 6U)

/* Miscellaneous */
#define IMU_RAW_NUM_BYTES          14U
#define RAW_IDX(reg)               ((size_t)((reg) - IMU_REG_ACCEL_XOUT_H))



                /* Private helper functions  */

static HAL_StatusTypeDef imu_read_who_am_i(I2C_HandleTypeDef *hi2c, uint8_t *who_am_i)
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

/* Helper function to read-modify-write a bitfield in a single register and verify with readback */
static HAL_StatusTypeDef imu_update_reg_bits(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t mask, uint8_t value)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t rx_byte = 0;

    /* Read current register value */
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        reg,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    /* Clear target bits, then insert new value */
    uint8_t tx_byte = (uint8_t)((rx_byte & ~mask) | (value & mask));

    status = HAL_I2C_Mem_Write(
        hi2c,
        IMU_I2C_ADDR_8BIT,
        reg,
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
        reg,
        I2C_MEMADD_SIZE_8BIT,
        &rx_byte,
        1,
        IMU_I2C_TIMEOUT_MS
    );
    if (status != HAL_OK)
    {
        return status;
    }

    if ((rx_byte & mask) != (value & mask))
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

static HAL_StatusTypeDef imu_wake_up(I2C_HandleTypeDef *hi2c)
{
    return imu_update_reg_bits(hi2c, IMU_REG_PWR_MGMT_1, IMU_PWR_MGMT_1_SLEEP_MASK, 0U);
}

static HAL_StatusTypeDef imu_set_accel_range(I2C_HandleTypeDef *hi2c)
{
    return imu_update_reg_bits(hi2c, IMU_REG_ACCEL_CONFIG, IMU_AFS_SEL_MASK, IMU_AFS_SEL_4G);
}

static HAL_StatusTypeDef imu_set_gyro_range(I2C_HandleTypeDef *hi2c)
{
    return imu_update_reg_bits(hi2c, IMU_REG_GYRO_CONFIG, IMU_FS_SEL_MASK, IMU_FS_SEL_500DPS);
}

static HAL_StatusTypeDef imu_read_raw(I2C_HandleTypeDef *hi2c, uint8_t *raw_data, size_t buffer_size)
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

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
} imu_raw_sample;

static bool imu_raw_combine(const uint8_t *raw_data, imu_raw_sample *raw, size_t buffer_size)
{
    if (raw_data == NULL || raw == NULL || buffer_size < IMU_RAW_NUM_BYTES)
    {
        return false;
    }

    raw->ax = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_ACCEL_XOUT_H)], raw_data[RAW_IDX(IMU_REG_ACCEL_XOUT_H) + 1U]);
    raw->ay = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_ACCEL_YOUT_H)], raw_data[RAW_IDX(IMU_REG_ACCEL_YOUT_H) + 1U]);
    raw->az = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_ACCEL_ZOUT_H)], raw_data[RAW_IDX(IMU_REG_ACCEL_ZOUT_H) + 1U]);

    raw->gx = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_GYRO_XOUT_H)],  raw_data[RAW_IDX(IMU_REG_GYRO_XOUT_H) + 1U]);
    raw->gy = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_GYRO_YOUT_H)],  raw_data[RAW_IDX(IMU_REG_GYRO_YOUT_H) + 1U]);
    raw->gz = bytes_to_int16(raw_data[RAW_IDX(IMU_REG_GYRO_ZOUT_H)],  raw_data[RAW_IDX(IMU_REG_GYRO_ZOUT_H) + 1U]);

    return true;
}


                /* Public functions */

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

    imu_raw_sample raw = {0};
    if (!imu_raw_combine(raw_data, &raw, sizeof(raw_data)))
    {
        return HAL_ERROR;
    }

    imu_sample scaled = {
        .acc_g = {
            .x = (float)raw.ax / IMU_ACCEL_LSB_PER_G,
            .y = (float)raw.ay / IMU_ACCEL_LSB_PER_G,
            .z = (float)raw.az / IMU_ACCEL_LSB_PER_G
        },
        .gyro_dps = {
            .x = (float)raw.gx / IMU_GYRO_LSB_PER_DPS,
            .y = (float)raw.gy / IMU_GYRO_LSB_PER_DPS,
            .z = (float)raw.gz / IMU_GYRO_LSB_PER_DPS
        }
    };

    *sample = scaled;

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

    status = imu_wake_up(hi2c);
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