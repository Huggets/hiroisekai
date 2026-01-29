#pragma once
#include <cassert>
#include <vulkan/vulkan.h>

#include "vulkan/exception/UnknownVulkanFunctionException.hpp"

namespace hrsk::graphics {
    class Library {
    public:
        explicit Library(bool enableValidationLayers);

        ~Library() noexcept;

        template<typename T>
        [[nodiscard]] T getInstanceProcAddr(const VkInstance instance, const char *pName) const {
            assert(vkGetInstanceProcAddr_ != nullptr);
            auto function = reinterpret_cast<T>(vkGetInstanceProcAddr_(instance, pName));
            if (!function) {
                throw vulkan::UnknownVulkanFunctionException(pName);
            }
            return function;
        }

        [[nodiscard]] bool validationLayersEnabled() const noexcept {
            return enableValidationLayers_;
        }

    private:
        bool glfwInitialized_;
        const bool enableValidationLayers_;

        PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr_;
    };
} // hrsk::graphics
