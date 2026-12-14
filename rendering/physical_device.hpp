#pragma once

#include <vulkan/vulkan.h>

#include <optional>
#include <cstdint>

struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;

    bool isComplete() const {
        return graphicsFamily.has_value();
    }
};

class PhysicalDevice {
public:
    explicit PhysicalDevice(VkInstance instance);

    VkPhysicalDevice get() const {
        return physicalDevice;
    }

    QueueFamilyIndices getQueueFamilyIndices() const {
        return queueFamilyIndices;
    }

private:
    void pickPhysicalDevice(VkInstance instance);
    bool isDeviceSuitable(VkPhysicalDevice device) const;

    QueueFamilyIndices findQueueFamilies(
        VkPhysicalDevice device
    ) const;

    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    QueueFamilyIndices queueFamilyIndices;
};