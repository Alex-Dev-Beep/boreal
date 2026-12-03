#pragma once

#include <vulkan/vulkan.hpp>
#include <VkBootstrap.h>

#include <vulkan/physical_device.hpp>

class Device final {
public:
    explicit Device(const PhysicalDevice& physicalDevice);
    ~Device();

    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;

    Device(Device&& other) noexcept;
    Device& operator=(Device&& other) noexcept;

    [[nodiscard]]
    VkDevice get() const noexcept;

    [[nodiscard]]
    const vkb::Device& getVkbDevice() const noexcept;

    [[nodiscard]]
    VkQueue getGraphicsQueue() const noexcept;

    [[nodiscard]]
    VkQueue getPresentQueue() const noexcept;

private:
    vkb::Device vkbDevice{};
    VkQueue graphicsQueue{};
    VkQueue presentQueue{};

    void create(const PhysicalDevice& physicalDevice);
    void destroy() noexcept;
};