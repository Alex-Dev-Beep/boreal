#include "window.hpp"
#include "instance.hpp"
#include "physical_device.hpp"
#include "device.hpp"
#include "surface.hpp"

int main() {
    Window window("Boreal", 640, 480);
    Instance instance;
    Surface surface(instance.get(), window.get());
    PhysicalDevice physicalDevice(instance.get(), surface.get());
    Device device(physicalDevice.get(), surface.get());

    while (!window.shouldClose()) {
        window.pollEvents();
    }

    return 0;
}