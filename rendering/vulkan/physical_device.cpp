#include <vulkan/physical_device.hpp>
#include <vulkan/vulkan_context.hpp>

#include <iostream>

void PhysicalDevice::pickPhysicalDevice(VulkanContext& context) {

    vkb::PhysicalDeviceSelector selector{
        context.getInstance().getVkbInstance()
    };

    auto phys_ret = selector
        .set_surface(context.getSurface().getSurface())
        .select();

    if (!phys_ret) {
        std::cerr << "Failed to select Vulkan Physical Device. Error: " << phys_ret.error().message() << "\n";
        if (phys_ret.error() == vkb::PhysicalDeviceError::no_suitable_device) {
            const auto& detailed_reasons = phys_ret.detailed_failure_reasons();
            if (!detailed_reasons.empty()) {
                std::cerr << "GPU Selection failure reasons:\n";
                for (const std::string& reason : detailed_reasons) {
                    std::cerr << reason << "\n";
                }
            }
        }

        throw std::runtime_error("Failed to select Vulkan Physical Device");
    }
}

PhysicalDevice::PhysicalDevice(VulkanContext& context) {
    std::cout << "Selecting Vulkan physical device..." << std::endl;

    pickPhysicalDevice(context);

    std::cout << "Vulkan physical device selected successfully." << std::endl;
}

PhysicalDevice::~PhysicalDevice() {
    // No explicit cleanup needed for vkb::PhysicalDevice
}