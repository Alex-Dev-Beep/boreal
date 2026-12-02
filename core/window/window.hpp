#pragma once

#include <SDL3/SDL.h>

class Window final {
public:
    Window(int width, int height, const char* title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    [[nodiscard]]
    SDL_Window* getWindow() const noexcept;

    [[nodiscard]]
    int getWidth() const noexcept;

    [[nodiscard]]
    int getHeight() const noexcept;

private:
    SDL_Window* sdlWindow = nullptr;
    int width = 0;
    int height = 0;

    void create(int width, int height, const char* title);
    void destroy() noexcept;
};