#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <stdbool.h>

static const float pi = 3.1415927f;
static const float tolerance = 1e-4f;

float deg_to_rad(float degrees) 
{
    return degrees * (pi / 180.0f);
}

float rad_to_deg(float radians)
{
    return radians * (180.0f / pi);
}

// UNIT TESTING

bool approximately_equal(float measurement_1, float measurement_2)
{
    return fabsf(measurement_1 - measurement_2) < tolerance; // returns True if close enough
}

void test_deg_to_rad(void)
{
    assert(approximately_equal(deg_to_rad(0.0f), 0.0f));
    assert(approximately_equal(deg_to_rad(45.0f), 0.7853981f));
    assert(approximately_equal(deg_to_rad(-90.0f), -1.5707963f));
}

void test_rad_to_deg(void)
{
    assert(approximately_equal(rad_to_deg(0.0f), 0.0f));
    assert(approximately_equal(rad_to_deg(0.7853982f), 45.0f));
    assert(approximately_equal(rad_to_deg(1.5707963f), 90.0f));
    assert(approximately_equal(rad_to_deg(-3.1415927f), -180.0f));
}


void test_round_trip(void)
{
    float degrees = 194.0f;
    float radians = deg_to_rad(degrees);
    assert(approximately_equal(degrees, rad_to_deg(radians)));
    
}


int main(void)
{
    test_deg_to_rad();
    test_rad_to_deg();
    test_round_trip();
    printf("All tests passed!\n");
    return 0;
}