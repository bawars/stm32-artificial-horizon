#include <stdio.h>
#include "vec3.h"



int main(void)
{
        
        vec3 v1 = {1.0f, 2.0f, 3.0f};
        vec3 v2 = {1.f, 1.f, 0.f};



        float b = 2.3;

        vec3 scaled_v1 = scale_vec3(&v1, b);

        float length_v2 = length_vec3(&v2);
        printf("%f\n", length_v2);
	
	vec3 lengthened_scaled = scale_vec3(&scaled_v1, length_v2);
	printf("%f, %f, %f\n", lengthened_scaled.x, lengthened_scaled.y, lengthened_scaled.z);

        return 0;
}

