#pragma once

#include "world.h"

void init_cam(int scr_width, int scr_height);

void cam_render(const World *world, u8 *data);

void cam_sample(const World *world, u8 *data);
