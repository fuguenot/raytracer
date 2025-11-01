#include "vec.h"

#include <math.h>
#include <stdio.h>

Vec3 vec3_add(const Vec3 *u, const Vec3 *v) {
    return (Vec3) { .e1 = u->e1 + v->e1, .e2 = u->e2 + v->e2, .e3 = u->e3 + v->e3 };
}

void vec3_add_inplace(Vec3 *u, const Vec3 *v) {
    u->e1 += v->e1;
    u->e2 += v->e2;
    u->e3 += v->e3;
}

Vec3 vec3_sub(const Vec3 *u, const Vec3 *v) {
    return (Vec3) { .e1 = u->e1 - v->e1, .e2 = u->e2 - v->e2, .e3 = u->e3 - v->e3 };
}

void vec3_sub_inplace(Vec3 *u, const Vec3 *v) {
    u->e1 -= v->e1;
    u->e2 -= v->e2;
    u->e3 -= v->e3;
}

Vec3 vec3_scale(const Vec3 *u, f32 a) { return (Vec3) { .e1 = u->e1 * a, .e2 = u->e2 * a, .e3 = u->e3 * a }; }

void vec3_scale_inplace(Vec3 *u, f32 a) {
    u->e1 *= a;
    u->e2 *= a;
    u->e3 *= a;
}

Vec3 vec3_neg(const Vec3 *u) { return (Vec3) { .e1 = -u->e1, .e2 = -u->e2, .e3 = -u->e3 }; }

void vec3_neg_inplace(Vec3 *u) {
    u->e1 = -u->e1;
    u->e2 = -u->e2;
    u->e3 = -u->e3;
}

f32 vec3_dot(const Vec3 *u, const Vec3 *v) { return u->e1 * v->e1 + u->e2 * v->e2 + u->e3 * v->e3; }

Vec3 vec3_cross(const Vec3 *u, const Vec3 *v) {
    return (Vec3) { .e1 = u->e2 * v->e3 - u->e3 * v->e2,
                    .e2 = u->e1 * v->e3 - u->e3 * v->e1,
                    .e3 = u->e1 * v->e2 - u->e2 * v->e1 };
}

f32 vec3_mag2(const Vec3 *u) { return u->e1 * u->e1 + u->e2 * u->e2 + u->e3 * u->e3; }

f32 vec3_mag(const Vec3 *u) { return sqrtf(vec3_mag2(u)); }

Vec3 vec3_unit(const Vec3 *u) { return vec3_scale(u, 1 / vec3_mag(u)); }

void vec3_normalize(Vec3 *u) {
    f32 mag = vec3_mag(u);
    u->e1 /= mag;
    u->e2 /= mag;
    u->e3 /= mag;
}

void print_vec3(const Vec3 *u) { printf("[%f.5f %f.5f %f.5f]", u->e1, u->e2, u->e3); }

Vec3 lerp_vec3(const Vec3 *u, const Vec3 *v, f32 t) {
    Vec3 scaled_u = vec3_scale(u, t);
    Vec3 scaled_v = vec3_scale(v, 1 - t);
    return vec3_add(&scaled_u, &scaled_v);
}
