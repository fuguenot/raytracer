#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "camera.h"
#include "render.h"

#define SCR_WIDTH 800
#define SCR_HEIGHT 600

bool running = true;

u8 *data = NULL;

int main() {
    World *world = create_world();
    world_make_sphere(world, (Point) { .e3 = -1.f }, 0.5f);
    world_make_plane(world, (Vec3) { .e2 = 1.f }, (Point) { .e2 = -0.5f });

    init_cam(SCR_WIDTH, SCR_HEIGHT);

    data = calloc(SCR_WIDTH * 4 * SCR_HEIGHT, sizeof(u8));
    f32 start = (f32) clock() / CLOCKS_PER_SEC;
    cam_sample(world, data);
    f32 time = (f32) clock() / CLOCKS_PER_SEC - start;
    printf("Monte Carlo sampling with 10M samples took %.5f seconds\n", time);

    if (!init_sdl(SCR_WIDTH, SCR_HEIGHT)) return 1;
    update_sdl_tex(data);

    while (running) {
        if (!handle_events()) running = false;
        render();
    }

    free(data);
    destroy_world(world);
    deinit_sdl();
}
