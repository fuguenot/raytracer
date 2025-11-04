#include <stdio.h>
#include <stdlib.h>

#include "camera.h"
#include "render.h"

#define SCR_WIDTH 800
#define SCR_HEIGHT 600

bool running = true;

u8 *data = NULL;

int main() {
    if (!init_sdl(SCR_WIDTH, SCR_HEIGHT)) return 1;

    World *world = create_world();
    world_make_sphere(world, (Point) { .e3 = -1.f }, 0.5f);
    world_make_sphere(world, (Point) { .e2 = -100.5f, .e3 = -1.f }, 100.f);

    init_cam(SCR_WIDTH, SCR_HEIGHT);

    data = calloc(SCR_WIDTH * 4 * SCR_HEIGHT, sizeof(u8));
    cam_sample(world, data);
    update_sdl_tex(data);

    while (running) {
        if (!handle_events()) running = false;
        render();
    }
    
    free(data);
    destroy_world(world);
    deinit_sdl();
}
