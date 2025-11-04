#include "camera.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "trace.h"

#define FOCAL_LEN 1.f
#define VIEW_H 2.f

#define SAMPLES 10000000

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

void cam_sample(const World *world, u8 *data) {
    Vec3 tmp;

    Color *colors = calloc(scr_w * scr_h, sizeof(Color));
    usize *sample_n = calloc(scr_w * scr_h, sizeof(usize));
    memset(sample_n, 0, scr_w * scr_h * sizeof(usize));

    for (usize i = 0; i < SAMPLES; i++) {
        f32 x = (f32) rand() / RAND_MAX;
        f32 y = (f32) rand() / RAND_MAX;
        Point pt_o = view_ul;
        tmp = vec3_scale(&view_right, x);
        vec3_add_inplace(&pt_o, &tmp);
        tmp = vec3_scale(&view_down, y);
        vec3_add_inplace(&pt_o, &tmp);
        Vec3 ray_d = vec3_sub(&pt_o, &cam_o);
        vec3_normalize(&ray_d);
        Ray ray = { .o = cam_o, .d = ray_d };

        Color color = ray_color(&ray, world);

        Point pt = vec3_sub(&pt_o, &px_orig);
        int pxi = (int) (pt.e1 / view_w * scr_w);
        int pxj = -(int) (pt.e2 / view_h * scr_h);
        if (sample_n[pxj * scr_w + pxi]++ == 0) {
            colors[pxj * scr_w + pxi] = color;
        } else {
            vec3_add_inplace(&colors[pxj * scr_w + pxi], &color);
        }
        //  printf("(%d,%d) ==> (%f,%f,%f)\n", pxi, pxj, color.e1, color.e2, color.e3);
    }

    for (int pxj = 0; pxj < scr_h; pxj++) {
        for (int pxi = 0; pxi < scr_w; pxi++) {
            Color color = colors[pxj * scr_w + pxi];
            vec3_scale_inplace(&color, 1.f / sample_n[pxj * scr_w + pxi]);
            write_px(data, &color, pxi, pxj);
        }
    }

    free(colors);
    free(sample_n);
}
