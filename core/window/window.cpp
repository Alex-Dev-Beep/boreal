#include "window.hpp"

#include <stdexcept>

SDL_Window* Window::sdl_window = nullptr;

void Window::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(SDL_GetError());
    }

    sdl_window = SDL_CreateWindow(
        "Boreal",
        800,
        600,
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