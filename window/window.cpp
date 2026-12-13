#include "window.hpp"

Window::Window(const char* title, int width, int height) {
    _window = SDL_CreateWindow(title, width, height, SDL_WINDOW_VULKAN);
}

Window::~Window() {
    if (_window) {
        SDL_DestroyWindow(_window);
    }
}

void Window::pollEvents() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;

            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                running = false;
                break;
        }
    }
}

bool Window::shouldClose() const {
    return !running;
}

SDL_Window* Window::get() const {
    return _window;
}