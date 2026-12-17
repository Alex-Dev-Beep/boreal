#pragma once

#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan.h>

class Surface {
    public:
    Surface(VkInstance instance, SDL_Window* window);
    ~Surface();

    VkSurfaceKHR get() const { return surface; }

    private:
    VkSurfaceKHR surface;

    void create(VkInstance instance, SDL_Window* window);
    void cleanup();
};