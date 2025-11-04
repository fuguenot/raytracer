#pragma once

#include "ray.h"

typedef struct hit_t {
    Point p;
    Vec3 n;
    f32 t;
    bool front;
} Hit;

void copy_hit(Hit *dst, const Hit *src);

typedef struct sphere_t {
    Point o;
    f32 r;
} Sphere;

typedef struct plane_t {
    Vec3 n;
    Point p;
} Plane;

typedef enum objtype_e { OBJ_SPHERE, OBJ_PLANE } ObjType;

typedef struct obj_t Obj;

typedef struct objvtable_t {
    bool (*hit)(const Obj *obj, const Ray *ray, f32 ti, f32 tf, Hit *hit);
} ObjVTable;

struct obj_t {
    ObjType type;
    const ObjVTable *vtable;
    union {
        Sphere sphere;
        Plane plane;
    };
};

Obj *create_sphere(Point o, f32 r);
Obj *create_plane(Vec3 n, Point p);
void destroy_obj(Obj *obj);
