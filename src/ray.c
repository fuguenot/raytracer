#include "ray.h"

Point ray_at(const Ray *r, f32 t) {
    Vec3 traveled = vec3_scale(&r->d, t);
    return vec3_add(&r->o, &traveled);
}
