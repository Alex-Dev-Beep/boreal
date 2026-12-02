#include <vulkan/surface.hpp>

#include <SDL3/SDL_vulkan.h>

#include <stdexcept>
#include <string>
#include <utility>

Surface::Surface(VkInstance instance, SDL_Window* window)
    : instance(instance) {
    create(window);
}

Surface::~Surface() noexcept {
    destroy();
}

Surface::Surface(Surface&& other) noexcept
    : instance(std::exchange(other.instance, VK_NULL_HANDLE)),
      surface(std::exchange(other.surface, VK_NULL_HANDLE)) {}

Surface& Surface::operator=(Surface&& other) noexcept {
    if (this != &other) {
        destroy();
        instance = std::exchange(other.instance, VK_NULL_HANDLE);
        surface = std::exchange(other.surface, VK_NULL_HANDLE);
    }

    return *this;
}

void Surface::create(SDL_Window* window) {
    if (!SDL_Vulkan_CreateSurface(
        window,
        instance,
        nullptr,
        &surface
    )) {
        throw std::runtime_error(
            std::string("Failed to create Vulkan surface: ") + SDL_GetError()
        );
    }
}

void Surface::destroy() noexcept {
    if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;
        instance = VK_NULL_HANDLE;
    }
}

VkSurfaceKHR Surface::getSurface() const noexcept {
    return surface;
}