#include "window.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

Window::Window(int width, int height, const char* title) {
    create(width, height, title);
}

Window::~Window() {
    destroy();
}

void Window::create(int width, int height, const char* title) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(SDL_GetError());
    }

    sdlWindow = SDL_CreateWindow(
        title,
        width,
        height,
        SDL_WINDOW_VULKAN
    );

    if (!sdlWindow) {
        const std::string error = SDL_GetError();
        SDL_Quit();
        throw std::runtime_error(error);
    }

    this->width = width;
    this->height = height;
}

void Window::destroy() noexcept {
    if (sdlWindow) {
        SDL_DestroyWindow(sdlWindow);
        sdlWindow = nullptr;
    }

    SDL_Quit();
}

SDL_Window* Window::getWindow() const noexcept {
    return sdlWindow;
}

int Window::getWidth() const noexcept {
    return width;
}

int Window::getHeight() const noexcept {
    return height;
}