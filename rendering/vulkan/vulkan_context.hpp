#pragma once

#include <SDL3/SDL.h>

#include <vulkan/instance.hpp>
#include <vulkan/surface.hpp>
#include <vulkan/physical_device.hpp>
#include <vulkan/device.hpp>
#include <vulkan/swapchain.hpp>

class VulkanContext final {
public:
    explicit VulkanContext(SDL_Window* window);

    VulkanContext(const VulkanContext&) = delete;
    VulkanContext& operator=(const VulkanContext&) = delete;
    VulkanContext(VulkanContext&&) = delete;
    VulkanContext& operator=(VulkanContext&&) = delete;

    [[nodiscard]]
    Instance& getInstance() noexcept;

    [[nodiscard]]
    const Instance& getInstance() const noexcept;

    [[nodiscard]]
    Surface& getSurface() noexcept;

    [[nodiscard]]
    const Surface& getSurface() const noexcept;

    [[nodiscard]]
    PhysicalDevice& getPhysicalDevice() noexcept;

    [[nodiscard]]
    const PhysicalDevice& getPhysicalDevice() const noexcept;

    [[nodiscard]]
    Device& getDevice() noexcept;

    [[nodiscard]]
    const Device& getDevice() const noexcept;

private:
    Instance instance;
    Surface surface;
    PhysicalDevice physicalDevice;
    Device device;
    Swapchain swapchain;
};