#ifndef VEC3_H
#define VEC3_H

typedef struct vec3
{
        float x, y, z;
} vec3;

vec3 add_vec3(const vec3 *u, const vec3 *v);

vec3 scale_vec3(const vec3 *v, float a);

float length_vec3(const vec3 *v);


#endif
