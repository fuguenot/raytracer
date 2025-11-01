#pragma once

#include "types.h"

typedef struct vec3_t {
    f32 e1, e2, e3;
} Vec3;

typedef Vec3 Point;

Vec3 vec3_add(const Vec3 *u, const Vec3 *v);
void vec3_add_inplace(Vec3 *u, const Vec3 *v);
Vec3 vec3_sub(const Vec3 *u, const Vec3 *v);
void vec3_sub_inplace(Vec3 *u, const Vec3 *v);
Vec3 vec3_scale(const Vec3 *u, f32 a);
void vec3_scale_inplace(Vec3 *u, f32 a);
Vec3 vec3_neg(const Vec3 *u);
void vec3_neg_inplace(Vec3 *u);
f32 vec3_dot(const Vec3 *u, const Vec3 *v);
Vec3 vec3_cross(const Vec3 *u, const Vec3 *v);
f32 vec3_mag2(const Vec3 *u);
f32 vec3_mag(const Vec3 *u);
Vec3 vec3_unit(const Vec3 *u);
void vec3_normalize(Vec3 *u);
void print_vec3(const Vec3 *u);
Vec3 lerp_vec3(const Vec3 *u, const Vec3 *v, f32 t);
