#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include <vulkan/vulkan_context.hpp>
#include <window/window.hpp>

void run() {
    VulkanContext context;

    context.initVulkan(window.getWindow());
    context.mainLoop();
    context.cleanup();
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
