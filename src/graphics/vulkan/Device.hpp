#pragma once

#include "../Library.hpp"
#include "PhysicalDevice.hpp"

namespace hrsk::graphics::vulkan {
    class Device {
    public:
        explicit Device(const Library &library, const Instance &instance, const PhysicalDevice &physicalDevice);

        ~Device() noexcept;

        template<typename T>
        [[nodiscard]] T getDeviceProcAddr(const char *name) const {
            assert(getDeviceProcAddr_ != nullptr);
            auto function = reinterpret_cast<T>(getDeviceProcAddr_(device_, name));
            if (!function) {
                throw UnknownVulkanFunctionException(name);
            }
            return function;
        }

    private:
        VkDevice device_;
        VkQueue graphicsQueue_;
        VkQueue computeQueue_;
        VkQueue transferQueue_;

        PFN_vkDestroyDevice destroyDevice_;
        PFN_vkGetDeviceProcAddr getDeviceProcAddr_;
    };
} // hrsk::graphics::vulkan
