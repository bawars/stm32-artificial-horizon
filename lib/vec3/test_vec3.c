
#include "vec3.h"
#include <assert.h>
#include <stdio.h>
#include <stddef.h>
#include <math.h>
#include <stdbool.h>

typedef struct {
    vec3 u;
    vec3 v;
    vec3 exp;
} add_test_case;

typedef struct {
    vec3 v;
    float a;
    vec3 exp;
} scale_test_case;


typedef struct {
    vec3 v;
    float exp;
} length_test_case;

const float TOL = 1e-5f;


static bool close_enough(float m1, float m2, float tol)
{
    return fabsf(m1 - m2) < tol;    // returns true if < tol
}

static void helper_test_vec3_scale(scale_test_case test_case)
{    
    vec3 v_scaled = vec3_scale(&(test_case.v), test_case.a);

    assert(close_enough(test_case.exp.x, v_scaled.x, TOL));
    assert(close_enough(test_case.exp.y, v_scaled.y, TOL));
    assert(close_enough(test_case.exp.z, v_scaled.z, TOL));
}



static void helper_check_vec3_add(vec3 u, vec3 v, vec3 expected)
{
    vec3 w = vec3_add(&u, &v);

    assert(w.x == expected.x);
    assert(w.y == expected.y);
    assert(w.z == expected.z);
}

static void helper_test_vec3_length(length_test_case test_case)
{
    float actual_length = vec3_length(&test_case.v);
    assert(close_enough(actual_length, test_case.exp, TOL));
}


int main(void)
{
    // store test_cases to be employed
    add_test_case add_tests[] = {
        {{4.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {4.0f, 1.0f, 0.0f}},
        {{2.0f, 4.0f, 6.0f}, {1.0f, 3.0f, 5.0f}, {3.0f, 7.0f, 11.0f}},
        {{5.0f, -3.0f, 2.0f}, {-2.0f, 7.0f, -4.0f}, {3.0f, 4.0f, -2.0f}},
        {{-8.0f, -2.0f, -5.0f}, {-3.0f, -6.0f, -1.0f}, {-11.0f, -8.0f, -6.0f}},
        {{1.5f, 2.25f, -0.5f}, {0.25f, -1.5f, 3.75f}, {1.75f, 0.75f, 3.25f}},
        {{7.0f, -4.0f, 9.0f}, {-7.0f, 4.0f, -9.0f}, {0.f, 0.f, 0.f}},
    };

    // loop length; use sizeof() operator
    size_t n = sizeof(add_tests) / sizeof(add_tests[0]);

    for (size_t i = 0; i < n; i++){
        helper_check_vec3_add(add_tests[i].u, add_tests[i].v, add_tests[i].exp);
    }

    scale_test_case test_cases[] = {
        {{1.0f, 2.0f, 3.0f}, 2.0f, {2.0f, 4.0f, 6.0f}},
        {{4.0f, 8.0f, 12.0f}, 0.5f, {2.0f, 4.0f, 6.0f}},
        {{1.0f, -2.0f, 3.0f}, -2.0f, {-2.0f, 4.0f, -6.0f}},
        {{3.0f, 5.0f, -7.0f}, 0.0f, {0.0f, 0.0f, 0.0f}},
        {{-3.0f, 4.0f, 9.0f}, 1.0f, {-3.0f, 4.0f, 9.0f}},
        {{0.0f, 0.0f, 0.0f}, 5.0f, {0.0f, 0.0f, 0.0f}},
        {{-2.0f, 3.0f, -4.0f}, 3.0f, {-6.0f, 9.0f, -12.0f}},
        {{1.5f, -2.5f, 4.0f}, 2.0f, {3.0f, -5.0f, 8.0f}},
        {{8.0f, -4.0f, 2.0f}, -0.25f, {-2.0f, 1.0f, -0.5f}},
        {{100.0f, -200.0f, 50.0f}, 0.01f, {1.0f, -2.0f, 0.5f}}
    };

    size_t m = sizeof(test_cases) / sizeof(test_cases[0]);

    for (size_t i = 0; i < m; i++){
        helper_test_vec3_scale(test_cases[i]);
    }

    length_test_case length_tests[] = {
        {{3.0f, 4.0f, 0.0f}, 5.0f},
        {{1.0f, 2.0f, 2.0f}, 3.0f},
        {{0.0f, 0.0f, 0.0f}, 0.0f},
        {{0.0f, 0.0f, 7.0f}, 7.0f},
        {{-3.0f, -4.0f, 0.0f}, 5.0f},
        {{-2.0f, 3.0f, -6.0f}, 7.0f},
        {{1.0f, 1.0f, 1.0f}, 1.7320508f},
        {{0.5f, 0.0f, 0.0f}, 0.5f},
        {{6.0f, 8.0f, 0.0f}, 10.0f},
        {{2.0f, -3.0f, 6.0f}, 7.0f}
    };

    size_t k = sizeof(length_tests) / sizeof(length_tests[0]);
    for (size_t i = 0; i < k; i++){
        helper_test_vec3_length(length_tests[i]);
    }

    printf("All tests passed!\n");
    return 0;
}
