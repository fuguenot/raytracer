#pragma once

#include "types.h"

bool init_sdl(int scr_width, int scr_height);
void deinit_sdl();

bool handle_events();
bool update_sdl_tex(u8 *data);
bool render();
