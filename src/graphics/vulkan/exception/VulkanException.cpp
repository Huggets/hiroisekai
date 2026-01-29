#include "../VulkanException.hpp"

namespace hrsk::graphics::vulkan {
    VulkanException::VulkanException(const char *message) : message_(message) {
    }

    const char *VulkanException::what() const noexcept {
        return message_.c_str();
    }
} // hrsk::graphics::vulkan
