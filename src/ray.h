#pragma once

#include "vec.h"

typedef struct ray_t {
    Point o;
    Vec3 d;
} Ray;

Point ray_at(const Ray *r, f32 t);
