#include "attitude.h"

/* calculates roll and pitch angles in degrees from acceleromter data */
bool calculate_attitude(const imu_sample *sample,  Attitude_deg *attitude)
{

    if (!sample || !attitude){
        return false;
    }

    float ax = sample->acc_g.x;
    float ay = sample->acc_g.y;
    float az = sample->acc_g.z;

    float horiz_g = sqrtf(ay * ay + az * az);
    attitude->pitch = atan2f(-ax, horiz_g) * RAD_TO_DEG;

    // prevent roll from jittering when pitch close to vertical
    if (horiz_g > MIN_HORIZONTAL_G) {
        attitude->roll = atan2f(ay, az) * RAD_TO_DEG;
        attitude->roll_valid = true;
    }
    // Otherwise, hold the previous valid attitude->roll value instead of dividing noise
    
    return true;
}