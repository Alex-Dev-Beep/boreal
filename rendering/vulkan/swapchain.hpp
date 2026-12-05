#pragma once

#include <vulkan/vulkan.hpp>
#include <VkBootstrap.h>

class Device;

class Swapchain final {
public:
    Swapchain(const Device& device);
    ~Swapchain();

    Swapchain(const Swapchain&) = delete;
    Swapchain& operator=(const Swapchain&) = delete;

    Swapchain(Swapchain&& other) noexcept;
    Swapchain& operator=(Swapchain&& other) noexcept;

    [[nodiscard]]
    VkSwapchainKHR get() const noexcept;

    [[nodiscard]]
    const vkb::Swapchain& getVkbSwapchain() const noexcept;

private:
    vkb::Swapchain vkbSwapchain{};
    vkb::Device vkbDevice{};

    void create(const Device& device);
    void destroy() noexcept;
};
