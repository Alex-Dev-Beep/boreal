#include <vulkan/surface.hpp>
#include <vulkan/instance.hpp>
#include <window/window.hpp>

#include <iostream>
#include <SDL3/SDL_vulkan.h>

Surface::Surface() {
    std::cout << "Creating Vulkan surface..." << std::endl;

    Surface::createSurface();

    std::cout << "Vulkan surface created successfully." << std::endl;
}

Surface::~Surface() {
    destroySurface();
}

void Surface::createSurface() {
    bool sdl_result = SDL_Vulkan_CreateSurface(Window::getWindow(), Instance::getInstance(), nullptr, &Surface::surface);
    if (!sdl_result) {
        std::cerr << "Failed to create window surface. Error: " << std::to_string(sdl_result) << "\n";
        throw std::runtime_error("Failed to create window surface");
    }
}

void Surface::destroySurface() {
    if (Instance::getInstance() != VK_NULL_HANDLE && Surface::surface != VK_NULL_HANDLE) {
        vkb::destroy_surface(Instance::getInstance(), Surface::surface, nullptr);
    }
}
