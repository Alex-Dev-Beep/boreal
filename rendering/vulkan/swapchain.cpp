#include <vulkan/swapchain.hpp>
#include <vulkan/device.hpp>

#include <stdexcept>
#include <utility>

Swapchain::Swapchain(const Device& device) {
    create(device);
}

Swapchain::~Swapchain() {
    destroy();
}

Swapchain::Swapchain(Swapchain&& other) noexcept
    : vkbSwapchain(std::exchange(other.vkbSwapchain, {})) {}

Swapchain& Swapchain::operator=(Swapchain&& other) noexcept {
    if (this != &other) {
        destroy();
        vkbSwapchain = std::exchange(other.vkbSwapchain, {});
    }

    return *this;
}

void Swapchain::create(const Device& device) {
    vkb::SwapchainBuilder swapchainBuilder{
        device.getVkbDevice()
    };

    auto result = swapchainBuilder.build();

    if (!result) {
        throw std::runtime_error(
            "Failed to create Vulkan swapchain: " +
            result.error().message()
        );
    }

    vkbSwapchain = result.value();
}

void Swapchain::destroy() noexcept {
    if (vkbSwapchain) {
        vkb::destroy_swapchain(vkbSwapchain);
        vkbSwapchain = {};
    }
}

VkSwapchainKHR Swapchain::get() const noexcept {
    return vkbSwapchain.swapchain;
}

const vkb::Swapchain& Swapchain::getVkbSwapchain() const noexcept {
    return vkbSwapchain;
}