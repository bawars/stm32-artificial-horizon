#include "vec3/vec3.h"
#include <stddef.h>
#include <stdbool.h>
#include <stddef.h>
#include <imu.h>
#include <string.h>

#include "imu_processing.h"

#define Z_ADD_BIAS 0.145f
#define Z_DIV_BIAS 1.045f
#define X_ADD_BIAS 0.06f

bool imu_batch_init(ImuBatchState *batch)
{
    if (!batch) return false;

    memset(batch, 0, sizeof(*batch));

    return true;
}


bool imu_batch_step(ImuBatchState *batch, const imu_sample *sample, imu_sample *out)
{
    /* validate pointers */
    if (!batch || !sample || !out) {
        return false;
    }

    /* Calibration phase; collect IMU_CAL_SAMPLES data points to calibrate once at startup */
    if (!(batch->baseline_captured)) {

        batch->gyro_cal_sum = vec3_add(&batch->gyro_cal_sum, &sample->gyro_dps);
        batch->cal_count++;

        if (batch->cal_count >= IMU_CAL_SAMPLES) {

            batch->gyro_baseline.x = batch->gyro_cal_sum.x/(float)IMU_CAL_SAMPLES;
            batch->gyro_baseline.y = batch->gyro_cal_sum.y/(float)IMU_CAL_SAMPLES;
            batch->gyro_baseline.z = batch->gyro_cal_sum.z/(float)IMU_CAL_SAMPLES;
            
            batch->baseline_captured = true;
        }
        return false;
    }
    /* Runtime phase. Subtract gyro-bias */

    out->gyro_dps = vec3_sub(&(sample->gyro_dps), &(batch->gyro_baseline)); // subtract gyro bias
    out->acc_g.x = sample->acc_g.x - X_ADD_BIAS;
    out->acc_g.y = sample->acc_g.y;
    out->acc_g.z = (sample->acc_g.z + Z_ADD_BIAS)/Z_DIV_BIAS;

    
    return true;
    
}   

bool average_imu_field(const imu_sample *samples, size_t buffer_size, size_t field_offset, vec3 *average)
{
    /* average an array of type vec3 with (buffer_size) samples (=data_array) */

    if (!samples || !average || buffer_size == 0) {
        return false;
    }

    /* initialize placeholder struct */
    vec3 sum = {0.f, 0.f, 0.f};

    for (size_t i = 0; i < buffer_size; i++) {
        // jump to sample[i], then step forward by the field's byte offset
        const vec3 *v = (const vec3 *)((const uint8_t *)&samples[i] + field_offset);
        sum.x += v->x;
        sum.y += v->y;
        sum.z += v->z;
    }

    /* average sums across fields */
    average->x = sum.x / (float)buffer_size;
    average->y = sum.y / (float)buffer_size;
    average->z = sum.z / (float)buffer_size;

    return true;
}
