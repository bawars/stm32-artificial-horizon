#include "vec3/vec3.h"
#include <stddef.h>
#include <stdbool.h>
#include <stddef.h>
#include <imu.h>
#include "imu_processing.h"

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