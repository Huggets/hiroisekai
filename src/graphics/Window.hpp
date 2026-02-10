#pragma once

#include <GLFW/glfw3.h>

namespace hrsk::graphics {
    class Window {
    public:
        explicit Window(const char *title, int width, int height);

        ~Window() noexcept;

        void getSize(int &width, int &height) const {
            // TODO fix
            // glfwGetFramebufferSize(window_, &width, &height);
            width = width_;
            height = height_;
        }

    private:
        GLFWwindow *window_;
        const int width_;
        const int height_;
    };
} // hrsk::graphics