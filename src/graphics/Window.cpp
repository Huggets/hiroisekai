#include "Window.hpp"

#include <cassert>

namespace hrsk::graphics {
    Window::Window(const char *title, const int width, const int height)
        : window_(glfwCreateWindow(width, height, title, nullptr, nullptr)), width_(width), height_(height) {
        assert(window_ != nullptr);
    }

    Window::~Window() noexcept {
        if (window_ != nullptr) {
            glfwDestroyWindow(window_);
        }
    }
} // hrsk::graphics
