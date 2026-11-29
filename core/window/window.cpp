#include "window.hpp"

#include <stdexcept>
#include <iostream>

SDL_Window* Window::sdl_window = nullptr;
int Window::width = 0;
int Window::height = 0;

Window window(800, 600, "Boreal");

Window::Window(int width, int height, const char* title) {
    std::cout << "Initializing window..." << std::endl;

    Window::init(width, height, title);

    std::cout << "Window initialized." << std::endl;
}

Window::~Window() {
    Window::cleanup();
}

void Window::init(int w, int h, const char* title) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(SDL_GetError());
    }

    Window::width = w;
    Window::height = h;

    sdl_window = SDL_CreateWindow(
        title,
        w,
        h,
        SDL_WINDOW_VULKAN
    );

    if (!sdl_window) {
        throw std::runtime_error(SDL_GetError());
    }
}

void Window::cleanup() {
    SDL_DestroyWindow(sdl_window);
    SDL_Quit();
}