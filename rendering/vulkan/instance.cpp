#include "vulkan_context.hpp"

#include <VkBootstrap.h>

#include <iostream>
#include <stdexcept>

void VulkanContext::createInstance() {
    std::cout << "Creating Vulkan instance..." << std::endl;
    
    vkb::InstanceBuilder instance_builder;
    auto instance_ret = instance_builder.use_default_debug_messenger().request_validation_layers().build();

    if (!instance_ret) {
        std::cerr << "Failed to create Vulkan instance: " << instance_ret.error().message() << std::endl;
        throw std::runtime_error("Failed to create Vulkan instance");
    } else {
        std::cout << "Vulkan instance created successfully." << std::endl;
    }

    VulkanContext::instance = instance_ret.value().instance;
}