#include "obj.h"

#include <math.h>
#include <stdlib.h>

void copy_hit(Hit *dst, const Hit *src) {
    dst->p = src->p;
    dst->n = src->n;
    dst->t = src->t;
    dst->front = src->front;
}

void set_face_norm(Hit *hit, const Ray *ray, const Vec3 *out_n) {
    hit->front = vec3_dot(&ray->d, out_n) < 0.f;
    hit->n = hit->front ? *out_n : vec3_neg(out_n);
}

bool hit_sphere(const Obj *obj, const Ray *ray, f32 ti, f32 tf, Hit *hit) {
    Vec3 u = vec3_sub(&obj->sphere.o, &ray->o);
    f32 a = vec3_mag2(&ray->d);
    f32 h = vec3_dot(&ray->d, &u);
    f32 c = vec3_mag2(&u) - obj->sphere.r * obj->sphere.r;
    f32 d = h * h - a * c;

    if (d < 0.f) return false;
    f32 sqrt_d = sqrtf(d);

    f32 root = (h - sqrt_d) / a;
    if (root <= ti || root >= tf) {
        root = (h + sqrt_d) / a;
        if (root <= ti || root >= tf) return false;
    }
    hit->t = root;
    hit->p = ray_at(ray, root);
    Vec3 out_n = hit->p;
    vec3_sub_inplace(&out_n, &obj->sphere.o);
    vec3_scale_inplace(&out_n, 1.f / obj->sphere.r);
    set_face_norm(hit, ray, &out_n);
    return true;
}

const ObjVTable sphere_vtable = { .hit = &hit_sphere };

Obj *create_sphere(Point o, f32 r) {
    Obj *obj = malloc(sizeof(Obj));
    if (obj == NULL) return NULL;
    obj->type = OBJ_SPHERE;
    obj->vtable = &sphere_vtable;
    obj->sphere = (Sphere) { o, r };
    return obj;
}

bool hit_plane(const Obj *obj, const Ray *ray, f32 ti, f32 tf, Hit *hit) {
    f32 denom = vec3_dot(&ray->d, &obj->plane.n);
    if (denom == 0) return false;
    Vec3 u = vec3_sub(&obj->plane.p, &ray->o);
    f32 root = vec3_dot(&u, &obj->plane.n) / denom;
    if (root <= ti || root >= tf) return false;
    hit->t = root;
    hit->p = ray_at(ray, root);
    Vec3 out_n = obj->plane.n;
    return true;
}

const ObjVTable plane_vtable = { .hit = &hit_plane };

Obj *create_plane(Vec3 n, Point p) {
    Obj *obj = malloc(sizeof(Obj));
    if (obj == NULL) return NULL;
    obj->type = OBJ_PLANE;
    obj->vtable = &plane_vtable;
    obj->plane = (Plane) { n, p };
    return obj;
}

void destroy_obj(Obj *obj) {
    free(obj);
}
