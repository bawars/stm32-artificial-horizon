#include "attitude.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define EPSILON 0.01f

static bool approx_equal(float a, float b, float tol)
{
    return fabsf(a - b) <= tol;
}

static void test_init_and_null_pointers(void)
{
    vec3 acc = {0.0f, 0.0f, 1.0f};
    vec3 gyro = {10.0f, 5.0f, 0.0f};
    Attitude_deg att = {99.0f, 99.0f, true};

    /* Should not crash on NULL or non-positive dt_s */
    attitude_init(NULL);
    assert(attitude_from_accel(acc, NULL) == false);
    assert(attitude_from_gyro(gyro, 0.01f, NULL) == false);
    assert(attitude_from_gyro(gyro, 0.0f, &att) == false);
    assert(attitude_from_gyro(gyro, -0.1f, &att) == false);

    /* Init should zero fields and clear roll_valid */
    attitude_init(&att);
    assert(approx_equal(att.roll, 0.0f, EPSILON));
    assert(approx_equal(att.pitch, 0.0f, EPSILON));
    assert(att.roll_valid == false);
}

static void test_level_orientation(void)
{
    Attitude_deg att;
    attitude_init(&att);

    /* Gravity pointing straight down (+Z) -> 0 deg roll, 0 deg pitch */
    vec3 acc = {0.0f, 0.0f, 1.0f};

    assert(attitude_from_accel(acc, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 0.0f, EPSILON));
    assert(approx_equal(att.pitch, 0.0f, EPSILON));
}

static void test_roll_angles(void)
{
    Attitude_deg att;
    attitude_init(&att);

    /* +90 deg roll (right side down -> +Y) */
    vec3 right_down = {0.0f, 1.0f, 0.0f};
    assert(attitude_from_accel(right_down, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 90.0f, EPSILON));
    assert(approx_equal(att.pitch, 0.0f, EPSILON));

    /* -45 deg roll (left side down -> -Y, +Z) */
    vec3 left_45 = {0.0f, -0.7071f, 0.7071f};
    assert(attitude_from_accel(left_45, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, -45.0f, EPSILON));
    assert(approx_equal(att.pitch, 0.0f, EPSILON));
}

static void test_pitch_angles(void)
{
    Attitude_deg att;
    attitude_init(&att);

    /* +45 deg pitch (nose up -> -X, +Z) */
    vec3 nose_up_45 = {-0.7071f, 0.0f, 0.7071f};
    assert(attitude_from_accel(nose_up_45, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 0.0f, EPSILON));
    assert(approx_equal(att.pitch, 45.0f, EPSILON));
}

static void test_startup_vertical_boot(void)
{
    Attitude_deg att;
    attitude_init(&att);

    /* Boot near vertical (-90 deg pitch); horiz_g < MIN_HORIZONTAL_G */
    vec3 vertical = {1.0f, 0.001f, -0.001f};
    assert(attitude_from_accel(vertical, &att) == true);
    assert(approx_equal(att.pitch, -90.0f, 0.2f));
    assert(att.roll_valid == false);  /* Roll must remain invalid */

    /* Tilt away from vertical -> roll becomes valid */
    vec3 tilted = {0.0f, 1.0f, 0.0f};
    assert(attitude_from_accel(tilted, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 90.0f, EPSILON));
}

static void test_gimbal_lock_hold_mid_run(void)
{
    Attitude_deg att;
    attitude_init(&att);

    /* Establish a valid roll first (45 deg) */
    vec3 rolled = {0.0f, 0.7071f, 0.7071f};
    assert(attitude_from_accel(rolled, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 45.0f, EPSILON));

    /* Pitch nearly straight up; roll should hold 45.0 deg and stay valid */
    vec3 vertical = {1.0f, 0.001f, -0.001f};
    assert(attitude_from_accel(vertical, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 45.0f, EPSILON));
}

static void test_gyro_integration(void)
{
    Attitude_deg att;
    attitude_init(&att);

    /* Rotate at +90 deg/s roll and -45 deg/s pitch for 0.5 seconds (in 5 steps of 0.1s) */
    vec3 rate = {90.0f, -45.0f, 0.0f};
    for (int i = 0; i < 5; i++) {
        assert(attitude_from_gyro(rate, 0.1f, &att) == true);
    }

    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 45.0f, EPSILON));
    assert(approx_equal(att.pitch, -22.5f, EPSILON));

    /* Simulate 5 minutes (300s) of stationary bias drift at 0.05 deg/s roll */
    attitude_init(&att);
    vec3 bias = {0.05f, 0.0f, 0.0f};
    for (int i = 0; i < 300; i++) {
        assert(attitude_from_gyro(bias, 1.0f, &att) == true);
    }
    assert(approx_equal(att.roll, 15.0f, EPSILON));
}

int main(void)
{
    test_init_and_null_pointers();
    test_level_orientation();
    test_roll_angles();
    test_pitch_angles();
    test_startup_vertical_boot();
    test_gimbal_lock_hold_mid_run();
    test_gyro_integration();

    printf("All tests pass!\n");
    return 0;
}