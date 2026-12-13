#include "window.hpp"

int main() {
    Window window("Boreal", 640, 480);

    while (!window.shouldClose()) {
        window.pollEvents();
    }

    return 0;
}