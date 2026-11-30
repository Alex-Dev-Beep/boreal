#pragma once

#include <vulkan/vulkan.h>
#include <memory>

class Surface {
public:
    Surface();
    ~Surface();
    VkSurfaceKHR getSurface() const;

private:
    static inline VkSurfaceKHR surface = VK_NULL_HANDLE;

    static void createSurface();
    static void destroySurface();
};