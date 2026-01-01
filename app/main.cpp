#include <simulation/window.hpp>

int main() {
    Window window(600, 400, "Robot movement interpolation");

    window.RunMessageLoop();

    return 0;
}
