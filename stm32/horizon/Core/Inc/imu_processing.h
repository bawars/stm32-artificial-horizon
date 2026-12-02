#ifndef IMU_PROCESSING_H
#define IMU_PROCESSING_H

#include "vec3/vec3.h"
#include <stddef.h>
#include <stdbool.h>
#include "imu.h"
#include <string.h>

#define IMU_CAL_SAMPLES 200

typedef struct {
    vec3 gyro_baseline;
    bool baseline_captured;
    vec3 gyro_cal_sum;
    size_t cal_count;
} ImuBatchState;

bool imu_batch_init(ImuBatchState *batch);

bool imu_batch_step(ImuBatchState *batch, const imu_sample *sample, imu_sample *out);

bool average_imu_field(const imu_sample *samples, size_t buffer_size, size_t field_offset, vec3 *average);

#endif