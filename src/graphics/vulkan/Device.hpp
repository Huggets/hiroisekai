#pragma once

#include "../Library.hpp"
#include "PhysicalDevice.hpp"
#include "Queue.hpp"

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

        [[nodiscard]] VkDevice vkDevice() const {
            return device_;
        }

        [[nodiscard]] const Queue &graphicsQueue() const {
            return graphicsQueue_;
        }

        [[nodiscard]] const Queue &computeQueue() const {
            return computeQueue_;
        }

        [[nodiscard]] const Queue &transferQueue() const {
            return transferQueue_;
        }

    private:
        VkDevice device_;
        Queue graphicsQueue_;
        Queue computeQueue_;
        Queue transferQueue_;

        PFN_vkDestroyDevice destroyDevice_;
        PFN_vkGetDeviceProcAddr getDeviceProcAddr_;
    };
} // hrsk::graphics::vulkan
