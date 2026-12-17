#pragma once

#include <vulkan/vulkan.h>

class Device {
public:
    explicit Device(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);

    VkDevice get() const {
        return device;
    }

private:
    VkDevice device;

    VkQueue graphicsQueue;
    VkQueue presentQueue;

    void createLogicalDevice(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);
    void cleanup();
};