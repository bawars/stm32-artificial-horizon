#include <stdio.h>
#include <math.h>
#include "vec3.h"

vec3 vec3_add(const vec3 *u, const vec3 *v) 
	/* const vec3 * , to not modify input structs, and to return new struct to caller 
	vec3 x,y,z
	*/
{
	vec3 w = {0};	// declare new struct (to be returned)
	
	if (!u || !v) {
		return w;
	}
	
	w.x = u->x + v->x;
	w.y = u->y + v->y;
	w.z = u->z + v->z;

	return w;
}

vec3 vec3_sub(const vec3 *u, const vec3 *v)
{
    vec3 w = {0};

    if (!u || !v) {
        return w;
    }

    w.x = u->x - v->x;
    w.y = u->y - v->y;
    w.z = u->z - v->z;

    return w;
}

vec3 vec3_scale(const vec3 *v, float a)
{
	vec3 v_scaled;

	v_scaled.x = a*(v->x);
	v_scaled.y = a*(v->y);
	v_scaled.z = a*(v->z);

	return v_scaled;
}


float vec3_length(const vec3 *v)
{
	float length = hypotf(hypotf(v->x, v->y), v->z); // hypotf over sqrtf for numerical robustness
	return length;
}


