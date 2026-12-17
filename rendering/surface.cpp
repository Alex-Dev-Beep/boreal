#include "surface.hpp"

#include <stdexcept>

Surface::Surface(VkInstance instance, SDL_Window* window) {
    create(instance, window);
}

Surface::~Surface() {
    cleanup();
}

void Surface::create(VkInstance instance, SDL_Window* window) {
    if (!SDL_Vulkan_CreateSurface(window, instance, nullptr, &surface)) {
        throw std::runtime_error(
            std::string("failed to create window surface: ") + SDL_GetError()
        );
    }
}

void Surface::cleanup() {
    // Implementation for cleaning up the Vulkan surface goes here
}