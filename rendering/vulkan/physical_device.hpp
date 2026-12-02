#pragma once

#include <vulkan/vulkan.h>
#include <VkBootstrap.h>

class PhysicalDevice final {
public:
    PhysicalDevice(const vkb::Instance& instance, VkSurfaceKHR surface);

    PhysicalDevice(const PhysicalDevice&) = delete;
    PhysicalDevice& operator=(const PhysicalDevice&) = delete;

    [[nodiscard]]
    VkPhysicalDevice get() const noexcept;

    [[nodiscard]]
    vkb::PhysicalDevice getVkbPhysicalDevice() const noexcept;

private:
    vkb::PhysicalDevice physicalDevice{};
};