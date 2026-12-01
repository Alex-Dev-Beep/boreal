
#include "instance.hpp"

#include <stdexcept>
#include <utility>

Instance::Instance() {
    create();
}

Instance::~Instance() {
    destroy();
}

Instance::Instance(Instance&& other) noexcept
    : instance(std::exchange(other.instance, {})) {}

Instance& Instance::operator=(Instance&& other) noexcept {
    if (this != &other) {
        destroy();
        instance = std::exchange(other.instance, {});
    }

    return *this;
}

void Instance::create() {
    vkb::InstanceBuilder builder;

    auto result = builder.build();

    if (!result) {
        throw std::runtime_error(
            "Failed to create Vulkan instance: " +
            result.error().message()
        );
    }

    instance = result.value();
}

void Instance::destroy() noexcept {
    if (instance) {
        vkb::destroy_instance(instance);
        instance = {};
    }
}

VkInstance Instance::get() const noexcept {
    return instance.instance;
}

const vkb::Instance& Instance::getVkbInstance() const noexcept {
    return instance;
}
