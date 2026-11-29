#pragma once

#include <vulkan/vulkan.h>

class VulkanContext {
    public:
    static inline VkInstance instance = VK_NULL_HANDLE;

    static void createInstance();

    static void initVulkan();
    static void mainLoop();
    static void cleanup();
};