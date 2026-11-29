#pragma once

#include <SDL3/SDL.h>

class Window {
    public:
    static SDL_Window* sdl_window;
    static void init();
    static void cleanup();
};