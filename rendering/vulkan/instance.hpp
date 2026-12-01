
#pragma once

#include <vulkan/vulkan.hpp>
#include <VkBootstrap.h>

class Instance final {
public:
    Instance();
    ~Instance();

    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;

    Instance(Instance&& other) noexcept;
    Instance& operator=(Instance&& other) noexcept;

    [[nodiscard]]
    VkInstance get() const noexcept;

    [[nodiscard]]
    const vkb::Instance& getVkbInstance() const noexcept;

private:
    vkb::Instance instance{};

    void create();
    void destroy() noexcept;
};
