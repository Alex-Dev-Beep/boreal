#pragma once

#include <vulkan/vulkan.h>
#include <SDL3/SDL.h>

class Surface {
public:
    Surface(VkInstance instance, SDL_Window* window);
    ~Surface();

    VkSurfaceKHR getSurface() const;

private:
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    void createSurface(SDL_Window* window);
    void destroySurface();
};