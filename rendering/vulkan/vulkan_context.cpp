#include <vulkan/vulkan_context.hpp>

VulkanContext::VulkanContext(SDL_Window* window)
    : instance(),
      surface(instance.get(), window),
      physicalDevice(instance.getVkbInstance(), surface.getSurface()),
      device(physicalDevice),
      swapchain(device) {}

Instance& VulkanContext::getInstance() noexcept {
    return instance;
}

const Instance& VulkanContext::getInstance() const noexcept {
    return instance;
}

Surface& VulkanContext::getSurface() noexcept {
    return surface;
}

const Surface& VulkanContext::getSurface() const noexcept {
    return surface;
}

PhysicalDevice& VulkanContext::getPhysicalDevice() noexcept {
    return physicalDevice;
}

const PhysicalDevice& VulkanContext::getPhysicalDevice() const noexcept {
    return physicalDevice;
}