#pragma once
#include <exception>
#include <string>

namespace hrsk::graphics::vulkan {
    class VulkanException : public std::exception {
    public:
        explicit VulkanException(const char *message);

        [[nodiscard]] const char *what() const noexcept override;

    private:
        const std::string message_;
    };
} // hrsk::graphics::vulkan
