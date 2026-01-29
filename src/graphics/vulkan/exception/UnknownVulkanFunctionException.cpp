#include "../UnknownVulkanFunctionException.hpp"

#include <format>

namespace hrsk::graphics::vulkan {
    UnknownVulkanFunctionException::UnknownVulkanFunctionException(const char *functionName)
        : VulkanException(std::format("unknown function: {}", functionName).c_str()) {
    }
} // namespace hrsk::graphics::vulkan
