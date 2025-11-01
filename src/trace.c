#include "trace.h"

Color ray_color(const Ray *ray, const World *world) {
    Hit hit;
    if (world_hit(world, ray, 0, 1000.f, &hit))
        return (Color) { 0.5f * (hit.n.e1 + 1.f), 0.5f * (hit.n.e2 + 1.f), 0.5f * (hit.n.e3 + 1.f) };

    Vec3 d = vec3_unit(&ray->d);
    Color white = { 1.f, 1.f, 1.f };
    Color blue = { 0.5f, 0.7f, 1.f };
    return lerp_vec3(&white, &blue, 0.5f * (d.e2 + 1.f));
}
