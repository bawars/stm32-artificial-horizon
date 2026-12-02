#include "attitude.h"


void attitude_init(Attitude_deg *attitude)
{
    if (attitude != NULL) {
        attitude->roll = 0.0f;
        attitude->pitch = 0.0f;
        attitude->roll_valid = false;
    }
}

/* calculates roll and pitch angles in degrees from acceleromter data */
bool attitude_from_accel(const vec3 acc_g,  Attitude_deg *attitude)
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


bool attitude_from_gyro(const vec3 gyro_dps, float dt_s, Attitude_deg *attitude)
/* compute roll and pitch values from integrating rotation rate over time (last reading) */
{
    if (!attitude || dt_s <= 0.0f){
        return false;
    } 

    attitude->roll += (gyro_dps.x)*dt_s;
    attitude->pitch += (gyro_dps.y)*dt_s;
    attitude->roll_valid = true;

    return true;
}

bool attitude_complementary_update(const Attitude_deg *acc_att,
                                   const vec3 gyro_dps,
                                   float dt_s,
                                   float alpha,
                                   Attitude_deg *attitude)
/* fuses gyro prediction with accelerometer tilt using a complementary filter */
{
    if (!acc_att || !attitude || dt_s <= 0.0f) {
        return false;
    }

    if (alpha < 0.0f || alpha > 1.0f) {
        return false;
    }

    /* First run: start from the accelerometer angle */    
    if (!attitude->roll_valid) {
        if (!acc_att->roll_valid) {
            return false;
        }

        *attitude = *acc_att;
        return true;
    }

    /* Predict next angle from previous filtered estimate + gyro rate */
    float pred_roll  = attitude->roll  + (gyro_dps.x * dt_s);
    float pred_pitch = attitude->pitch + (gyro_dps.y * dt_s);

    /* Blend gyro prediction toward accelerometer angle */
    attitude->pitch = (alpha * pred_pitch) + ((1.0f - alpha) * acc_att->pitch);

    if (acc_att->roll_valid) {
        attitude->roll = (alpha * pred_roll) + ((1.0f - alpha) * acc_att->roll);
    } 
    else {
    /* Use gyro roll only when accelerometer roll isn't valid */        
        attitude->roll = pred_roll;
    }

    return true;
}
