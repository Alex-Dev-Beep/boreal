#pragma once

#include <vulkan/vulkan.h>

class Instance {
public:
    Instance();
    ~Instance();

    void create();
    void cleanup();

    VkInstance get() const { return instance; }

private:
    VkInstance instance;
};