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
    Attitude_deg att = {99.0f, 99.0f, true};

    /* Should not crash on NULL */
    attitude_init(NULL);
    assert(calculate_attitude(acc, NULL) == false);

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

    assert(calculate_attitude(acc, &att) == true);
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
    assert(calculate_attitude(right_down, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, 90.0f, EPSILON));
    assert(approx_equal(att.pitch, 0.0f, EPSILON));

    /* -45 deg roll (left side down -> -Y, +Z) */
    vec3 left_45 = {0.0f, -0.7071f, 0.7071f};
    assert(calculate_attitude(left_45, &att) == true);
    assert(att.roll_valid == true);
    assert(approx_equal(att.roll, -45.0f, EPSILON));
    assert(approx_equal(att.pitch, 0.0f, EPSILON));
}


int main(void)
{
    test_init_and_null_pointers();
    test_level_orientation();
    test_roll_angles();


    printf("All tests pass!\n");
    return 0;
}