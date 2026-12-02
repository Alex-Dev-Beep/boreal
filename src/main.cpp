#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include <vulkan/vulkan_context.hpp>
#include <window/window.hpp>

void run() {
    Window window(800, 600, "Boreal");
    VulkanContext context(window.getWindow());

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
    }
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
