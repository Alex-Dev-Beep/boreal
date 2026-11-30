#pragma once

#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
#include <memory>

class Instance {
    public:
    Instance();
    ~Instance();

    static VkInstance getInstance() { return vkbInstance.instance; }

    private:
    static inline vkb::Instance vkbInstance{};
    static void createInstance();
    static void destroyInstance();
};
