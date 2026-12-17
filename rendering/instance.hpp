#pragma once

#include <vulkan/vulkan.h>

class Instance {
public:
    Instance();
    ~Instance();

    VkInstance get() const { return instance; }

private:
    VkInstance instance;

    void create();
    void cleanup();
};