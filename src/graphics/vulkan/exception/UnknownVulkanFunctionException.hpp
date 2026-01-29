#pragma once
#include "../VulkanException.hpp"

namespace hrsk::graphics::vulkan {
    class UnknownVulkanFunctionException : public VulkanException {
    public:
        explicit UnknownVulkanFunctionException(const char *functionName);
    };
} // hrsk::graphics::vulkan
