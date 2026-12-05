#include <vulkan/device.hpp>

#include <stdexcept>
#include <utility>
#include <iostream>

Device::Device(const PhysicalDevice& physicalDevice) {
    create(physicalDevice);
}

Device::~Device() {
    destroy();
}

Device::Device(Device&& other) noexcept
    : vkbDevice(std::exchange(other.vkbDevice, {})) {}

Device& Device::operator=(Device&& other) noexcept {
    if (this != &other) {
        destroy();
        vkbDevice = std::exchange(other.vkbDevice, {});
    }

    return *this;
}

void Device::create(const PhysicalDevice& physicalDevice) {
    vkb::DeviceBuilder deviceBuilder{ physicalDevice.getVkbPhysicalDevice() };

    auto result = deviceBuilder.build();

    if (!result) {
        throw std::runtime_error(
            "Failed to create Vulkan device: " +
            result.error().message()
        );
    }

    vkbDevice = result.value();

    auto graphicsQueueRet = vkbDevice.get_queue(vkb::QueueType::graphics);
    if (!graphicsQueueRet) {
        std::cerr << "Failed to get graphics queue. Error: " << graphicsQueueRet.error().message() << "\n";
        throw std::runtime_error(
            "Failed to get graphics queue: " +
            graphicsQueueRet.error().message()
        );
    }

    graphicsQueue = graphicsQueueRet.value();

    auto presentQueueRet = vkbDevice.get_queue(vkb::QueueType::present);
    if (!presentQueueRet) {
        std::cerr << "Failed to get present queue. Error: " << presentQueueRet.error().message() << "\n";
        throw std::runtime_error(
            "Failed to get present queue: " +
            presentQueueRet.error().message()
        );
    }

    presentQueue = presentQueueRet.value();
}

void Device::destroy() noexcept {
    if (vkbDevice) {
        vkb::destroy_device(vkbDevice);
        vkbDevice = {};
    }

    graphicsQueue = {};
    presentQueue = {};
}

VkDevice Device::get() const noexcept {
    return vkbDevice.device;
}

VkQueue Device::getGraphicsQueue() const noexcept {
    return graphicsQueue;
}

VkQueue Device::getPresentQueue() const noexcept {
    return presentQueue;
}

const vkb::Device& Device::getVkbDevice() const noexcept {
    return vkbDevice;
}
