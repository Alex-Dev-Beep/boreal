#pragma once

#include <vulkan/vulkan.h>
#include <memory>
#include <vulkan/instance.hpp>
#include <vulkan/surface.hpp>

class VulkanContext {
    public:
    void initVulkan();
    void mainLoop();
    void cleanup();

    private:
    std::unique_ptr<Instance> instance;
    std::unique_ptr<Surface> surface;
};