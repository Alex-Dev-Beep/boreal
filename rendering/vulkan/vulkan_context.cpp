#include "vulkan_context.hpp"

#include <window/window.hpp>

#include <memory>

void VulkanContext::initVulkan() {
    instance = std::make_unique<Instance>();
    surface = std::make_unique<Surface>();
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