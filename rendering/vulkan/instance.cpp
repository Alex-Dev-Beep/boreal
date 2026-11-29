#include "vulkan_context.hpp"
#include "instance.hpp"

#include <VkBootstrap.h>

#include <iostream>
#include <stdexcept>

Instance::Instance() {
    std::cout << "Creating Vulkan instance..." << std::endl;

    Instance::createInstance();

    std::cout << "Vulkan instance created successfully." << std::endl;
}

Instance::~Instance() {
    if (vkbInstance) {
        vkb::destroy_instance(vkbInstance);
    }
}

void Instance::createInstance() {
    vkb::InstanceBuilder instance_builder;
    auto instanceResult = instance_builder.use_default_debug_messenger().request_validation_layers().build();

    if (!instanceResult) {
        std::cerr << "Failed to create Vulkan instance: " << instanceResult.error().message() << std::endl;
        throw std::runtime_error("Failed to create Vulkan instance");
    }

    vkbInstance = instanceResult.value();
}