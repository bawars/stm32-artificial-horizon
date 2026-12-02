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



int main(void)
{
    test_init_and_null_pointers();

    printf("All tests pass!\n");
    return 0;
}