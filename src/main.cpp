#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include <vulkan/vulkan_context.hpp>

void run() {
    VulkanContext::initVulkan();
    VulkanContext::mainLoop();
    VulkanContext::cleanup();
}

int main() {
    try {
        run();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
