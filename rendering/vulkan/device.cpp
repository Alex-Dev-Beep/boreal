#include <vulkan/device.hpp>

#include <stdexcept>
#include <utility>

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
}

void Device::destroy() noexcept {
    if (vkbDevice) {
        vkb::destroy_device(vkbDevice);
    }
}

VkDevice Device::get() const noexcept {
    return vkbDevice.device;
}

const vkb::Device& Device::getVkbDevice() const noexcept {
    return vkbDevice;
}
