#pragma once

#include <vulkan/vulkan.h>

class VulkanContext {
    public:
    static void initVulkan();
    static void mainLoop();
    static void cleanup();
};