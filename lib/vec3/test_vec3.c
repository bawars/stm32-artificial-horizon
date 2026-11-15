
#include "vec3.h"
#include <assert.h>
#include <stdio.h>
#include <stddef.h>

typedef struct {
    vec3 u;
    vec3 v;
    vec3 exp;
} add_test_case;



static void helper_check_add_vec3(vec3 u, vec3 v, vec3 expected)
{
    vec3 w = add_vec3(&u, &v);

    assert(w.x == expected.x);
    assert(w.y == expected.y);
    assert(w.z == expected.z);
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
        helper_check_add_vec3(add_tests[i].u, add_tests[i].v, add_tests[i].exp);
    }


    printf("All tests passed!\n");
    return 0;
}
