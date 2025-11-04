#include "world.h"

#include <stdlib.h>

#define WORLD_DEFAULT_CAP 4

World *create_world() {
    World *world = malloc(sizeof(World));
    if (world == NULL) return NULL;
    world->cap = WORLD_DEFAULT_CAP;
    world->len = 0;
    world->objs = calloc(world->cap, sizeof(Obj *));
    if (world->objs == NULL) {
        free(world);
        return NULL;
    }
    return world;
}

void destroy_world(World *world) {
    clear_world(world);
    free(world->objs);
    free(world);
}

bool world_add(World *world, Obj *obj) {
    if (world->len == world->cap) {
        world->cap *= 2;
        Obj **new_objs = realloc(world->objs, world->cap * sizeof(Obj *));
        if (new_objs == NULL) return false;
        world->objs = new_objs;
    }
    world->objs[world->len++] = obj;
    return true;
}

bool world_make_sphere(World *world, Point o, f32 r) {
    Obj *obj = create_sphere(o, r);
    if (obj == NULL) return false;
    return world_add(world, obj);
}

bool world_make_plane(World *world, Vec3 n, Point p) {
    Obj *obj = create_plane(n, p);
    if (obj == NULL) return false;
    return world_add(world, obj);
}

void clear_world(World *world) {
    for (usize i = 0; i < world->len; i++) free(world->objs[i]);
    world->len = 0;
}

bool world_hit(const World *world, const Ray *ray, f32 ti, f32 tf, Hit *hit) {
    Hit tmp;
    f32 closest = tf;

    for (usize i = 0; i < world->len; i++) {
        if (world->objs[i]->vtable->hit(world->objs[i], ray, ti, closest, &tmp)) {
            closest = tmp.t;
            copy_hit(hit, &tmp);
        }
    }

    return closest != tf;
}
