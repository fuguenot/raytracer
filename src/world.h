#pragma once

#include "obj.h"

typedef struct world_t {
    Obj **objs;
    usize len;
    usize cap;
} World;

World *create_world();
void destroy_world(World *world);

bool world_make_sphere(World *world, Point o, f32 r);
bool world_make_plane(World *world, Vec3 n, Point p);
void clear_world(World *world);

bool world_hit(const World *world, const Ray *ray, f32 ti, f32 tf, Hit *hit);
