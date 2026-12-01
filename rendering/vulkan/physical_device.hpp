#pragma once

#include <vulkan/vulkan.h>
#include <VkBootstrap.h>

class VulkanContext;

class PhysicalDevice {
public:
    PhysicalDevice(VulkanContext& context);
    ~PhysicalDevice();

    static vkb::PhysicalDevice getVkbPhysicalDevice() {
        return vkbPhysicalDevice;
    }

private:
    static inline vkb::PhysicalDevice vkbPhysicalDevice{};

    static void pickPhysicalDevice(VulkanContext& context);
};