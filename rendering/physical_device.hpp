#pragma once

#include <vulkan/vulkan.h>

#include <optional>
#include <cstdint>

struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool isComplete() {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

class PhysicalDevice {
public:
    explicit PhysicalDevice(VkInstance instance, VkSurfaceKHR surface);

    VkPhysicalDevice get() const {
        return physicalDevice;
    }

    QueueFamilyIndices getQueueFamilyIndices() const {
        return queueFamilyIndices;
    }

private:
    void pickPhysicalDevice(VkInstance instance, VkSurfaceKHR surface);
    bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface) const;

    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    QueueFamilyIndices queueFamilyIndices;
};

const QueueFamilyIndices findQueueFamilies(
    VkPhysicalDevice device, 
    VkSurfaceKHR surface
);