#include "window.hpp"
#include "instance.hpp"

int main() {
    Window window("Boreal", 640, 480);
    Instance instance;

    while (!window.shouldClose()) {
        window.pollEvents();
    }

    return 0;
}