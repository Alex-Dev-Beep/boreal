#pragma once

#include <vulkan/vulkan.h>

class Device {
public:
    explicit Device(VkPhysicalDevice physicalDevice);

    VkDevice get() const {
        return device;
    }

private:
    VkDevice device;
    VkQueue graphicsQueue;

    void createLogicalDevice(VkPhysicalDevice physicalDevice);
};