#pragma once

#include <vulkan/vulkan.h>
#include <memory>

#include <vulkan/instance.hpp>
#include <vulkan/surface.hpp>
#include <vulkan/physical_device.hpp>

class VulkanContext {
public:
    void initVulkan(SDL_Window* window);
    void mainLoop();
    void cleanup();

    Instance& getInstance() {
        return *instance;
    }

    Surface& getSurface() {
        return *surface;
    }

private:
    std::unique_ptr<Instance> instance;
    std::unique_ptr<Surface> surface;
    std::unique_ptr<PhysicalDevice> physicalDevice;
};