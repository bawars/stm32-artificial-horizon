#ifndef IMU_PROCESSING_H
#define IMU_PROCESSING_H

#include "vec3/vec3.h"
#include <stddef.h>
#include <stdbool.h>
#include "imu.h"

bool average_imu_field(const imu_sample *samples, size_t buffer_size, size_t field_offset, vec3 *average);

static inline bool average_gyro_samples(const imu_sample *samples, size_t buffer_size, vec3 *average)
{
    return average_imu_field(samples, buffer_size, offsetof(imu_sample, gyro_dps), average);
}

static inline bool average_acc_samples(const imu_sample *samples, size_t buffer_size, vec3 *average)
{
    return average_imu_field(samples, buffer_size, offsetof(imu_sample, acc_g), average);
}

#endif