#include "render.h"

#include <SDL3/SDL.h>

int w, h;

SDL_Window *win;
SDL_Renderer *rend;
SDL_Texture *tex;

bool init_sdl(int scr_width, int scr_height) {
    w = scr_width;
    h = scr_height;
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        printf("%s\n", SDL_GetError());
        return false;
    }
    if (!SDL_CreateWindowAndRenderer("raytracer", scr_width, scr_height, 0, &win, &rend)) {
        printf("%s\n", SDL_GetError());
        deinit_sdl();
        return false;
    }
    if ((tex = SDL_CreateTexture(rend, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, scr_width, scr_height))
        == NULL) {
        printf("%s\n", SDL_GetError());
        deinit_sdl();
        return false;
    }
    return true;
}

void deinit_sdl() {
    if (tex != NULL) SDL_DestroyTexture(tex);
    if (rend != NULL) SDL_DestroyRenderer(rend);
    if (win != NULL) SDL_DestroyWindow(win);
    SDL_Quit();
}

bool handle_events() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT: return false;
        }
    }
    return true;
}

bool update_sdl_tex(u8 *data) {
    if (!SDL_UpdateTexture(tex, NULL, data, w * 4)) {
        printf("%s\n", SDL_GetError());
        deinit_sdl();
        return false;
    }
    return true;
}

bool render() {
    SDL_RenderClear(rend);
    SDL_RenderTexture(rend, tex, NULL, NULL);
    SDL_RenderPresent(rend);
    return true;
}
