#ifndef VEC3_H
#define VEC3_H

typedef struct vec3
{
        float x, y, z;
} vec3;

vec3 vec3_add(const vec3 *u, const vec3 *v);

vec3 vec3_sub(const vec3 *u, const vec3 *v);

vec3 vec3_scale(const vec3 *v, float a);

float vec3_length(const vec3 *v);


#endif
