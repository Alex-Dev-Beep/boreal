#include "vulkan_context.hpp"

#include <window/window.hpp>
#include <vulkan/instance.hpp>
#include <vulkan/surface.hpp>

void VulkanContext::initVulkan() {
    Instance instance;
    Surface surface;
}

void VulkanContext::cleanup() {

}

void VulkanContext::mainLoop() {
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
    }
}