#include "attitude.h"

/* calculates roll and pitch angles in degrees from acceleromter data */
bool calculate_attitude(const vec3 acc_g,  Attitude_deg *attitude)
{

    if (!attitude){
        return false;
    }

    float ax = acc_g.x;
    float ay = acc_g.y;
    float az = acc_g.z;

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

void attitude_init(Attitude_deg *attitude)
{
    if (attitude != NULL) {
        attitude->roll = 0.0f;
        attitude->pitch = 0.0f;
        attitude->roll_valid = false;
    }
}