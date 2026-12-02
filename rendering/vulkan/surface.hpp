#pragma once

#include <vulkan/vulkan.h>
#include <SDL3/SDL.h>

class Surface final {
public:
    Surface(VkInstance instance, SDL_Window* window);
    ~Surface() noexcept;

    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;

    Surface(Surface&& other) noexcept;
    Surface& operator=(Surface&& other) noexcept;

    [[nodiscard]]
    VkSurfaceKHR getSurface() const noexcept;

private:
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    void create(SDL_Window* window);
    void destroy() noexcept;
};