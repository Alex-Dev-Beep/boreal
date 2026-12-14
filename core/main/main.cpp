#include "window.hpp"
#include "instance.hpp"
#include "physical_device.hpp"

int main() {
    Window window("Boreal", 640, 480);
    Instance instance;
    PhysicalDevice physicalDevice(instance.get());

    while (!window.shouldClose()) {
        window.pollEvents();
    }

    return 0;
}