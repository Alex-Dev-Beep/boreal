#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

class Window {
    public:
    
    Window(const char* title, int width, int height);
    ~Window();
    
    void pollEvents();
    bool shouldClose() const;

    SDL_Window* get() const;

    private:

    SDL_Window* _window = nullptr;
    bool running = true;
};