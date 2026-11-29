#pragma once

#include <SDL3/SDL.h>

class Window {
    public:
    Window(int width, int height, const char* title);
    ~Window();

    static SDL_Window* getWindow() { return sdl_window; }
    static int getWidth() { return width; }
    static int getHeight() { return height; }

    private:
    static SDL_Window* sdl_window;
    static int width;
    static int height;
    
    static void init(int w, int h, const char* title);
    static void cleanup();
};

extern Window window;