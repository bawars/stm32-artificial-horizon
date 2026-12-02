#ifndef ATTITUDE_H
#define ATTITUDE_H

#include "vec3/vec3.h"
#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#define RAD_TO_DEG 57.2957795f
#define MIN_HORIZONTAL_G 0.05f  // ~3 degrees from vertical


typedef struct {
    float roll;
    float pitch;
    bool roll_valid;
} Attitude_deg;

bool attitude_from_accel(const vec3 acc_g,  Attitude_deg *attitude);

bool attitude_from_gyro(const vec3 gyro_dps, float dt_s, Attitude_deg *attitude);

void attitude_init(Attitude_deg *attitude);


bool attitude_complementary_update(const Attitude_deg *acc_att,
                                   const vec3 gyro_dps,
                                   float dt_s,
                                   float alpha,
                                   Attitude_deg *attitude);
                                   
#endif