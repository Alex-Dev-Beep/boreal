#include <vulkan/surface.hpp>
#include <vulkan/vulkan_context.hpp>
#include <window/window.hpp>

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <iostream>
#include <stdexcept>
#include <string>

Surface::Surface(VkInstance instance, SDL_Window* window)
    : instance(instance) {
    createSurface(window);
}

void Surface::createSurface(SDL_Window* window) {
    if (!SDL_Vulkan_CreateSurface(
        window,
        instance,
        nullptr,
        &surface
    )) {
        throw std::runtime_error(
            SDL_GetError()
        );
    }
}

Surface::~Surface() {
    destroySurface();
}

void Surface::destroySurface() {
    if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;
    }
}

VkSurfaceKHR Surface::getSurface() const {
    return surface;
}