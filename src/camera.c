#include "camera.h"

#include <stdio.h>
#include <stdlib.h>

#include "trace.h"

#define FOCAL_LEN 1.f
#define VIEW_H 2.f

int scr_w, scr_h;

f32 focal_len;
f32 view_w, view_h;
Point cam_o;
Vec3 view_right, view_down, px_right, px_down;
Point view_ul, px_orig;

void write_px(u8 *data, const Color *c, int x, int y) {
    int idx = y * scr_w * 4 + x * 4;
    data[idx] = 255;
    data[idx + 1] = (u8) (255.999f * c->e3);
    data[idx + 2] = (u8) (255.999f * c->e2);
    data[idx + 3] = (u8) (255.999f * c->e1);
}

void init_cam(int scr_width, int scr_height) {
    scr_w = scr_width;
    scr_h = scr_height;

    focal_len = FOCAL_LEN;

    view_h = VIEW_H;
    view_w = view_h * ((f32) scr_width / scr_height);

    cam_o = (Point) {};

    view_right = (Vec3) { .e1 = view_w };
    view_down = (Vec3) { .e2 = -view_h };
    px_right = vec3_scale(&view_right, 1.f / scr_width);
    px_down = vec3_scale(&view_down, 1.f / scr_height);

    view_ul = cam_o;
    Vec3 tmp = { .e3 = focal_len };
    vec3_sub_inplace(&view_ul, &tmp);
    tmp = vec3_scale(&view_right, 0.5f);
    vec3_sub_inplace(&view_ul, &tmp);
    tmp = vec3_scale(&view_down, 0.5f);
    vec3_sub_inplace(&view_ul, &tmp);

    px_orig = view_ul;
    tmp = vec3_add(&px_right, &px_down);
    vec3_scale_inplace(&tmp, 0.5f);
    vec3_add_inplace(&px_orig, &tmp);
}

void cam_render(const World *world, u8 *data) {
    Vec3 tmp;
    for (int j = 0; j < scr_h; j++) {
        //  printf("Scanning line %d (%d left)...\n", j + 1, scr_h - j);
        for (int i = 0; i < scr_w; i++) {
            Point px_o = px_orig;
            tmp = vec3_scale(&px_right, i);
            vec3_add_inplace(&px_o, &tmp);
            tmp = vec3_scale(&px_down, j);
            vec3_add_inplace(&px_o, &tmp);
            Vec3 ray_d = vec3_sub(&px_o, &cam_o);
            vec3_normalize(&ray_d);
            Ray r = { .o = cam_o, .d = ray_d };

            Color c = ray_color(&r, world);

            write_px(data, &c, i, j);
        }
    }
}
