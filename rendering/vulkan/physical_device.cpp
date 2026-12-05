#include <vulkan/physical_device.hpp>

#include <iostream>
#include <stdexcept>
#include <string>

PhysicalDevice::PhysicalDevice(const vkb::Instance& instance, VkSurfaceKHR surface) {

    auto result = vkb::PhysicalDeviceSelector{instance}.set_surface(surface).select();

    if (!result) {
        std::cerr << "Failed to select Vulkan Physical Device. Error: "
                  << result.error().message() << "\n";
        if (result.error() == vkb::PhysicalDeviceError::no_suitable_device) {
            const auto& detailed_reasons = result.detailed_failure_reasons();
            if (!detailed_reasons.empty()) {
                std::cerr << "GPU Selection failure reasons:\n";
                for (const std::string& reason : detailed_reasons) {
                    std::cerr << reason << "\n";
                }
            }
        }

        throw std::runtime_error("Failed to select Vulkan Physical Device");
    }

    physicalDevice = result.value();
}

const VkPhysicalDevice PhysicalDevice::get() const noexcept {
    return physicalDevice.physical_device;
}

const vkb::PhysicalDevice PhysicalDevice::getVkbPhysicalDevice() const noexcept {
    return physicalDevice;
}