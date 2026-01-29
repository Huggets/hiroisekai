#pragma once

#include "../Library.hpp"
#include "PhysicalDevice.hpp"

namespace hrsk::graphics::vulkan {
    class Device {
    public:
        explicit Device(const Library &library, const Instance &instance, const PhysicalDevice &physicalDevice);

        ~Device() noexcept;

    private:
        VkDevice device_;
        VkQueue graphicsQueue_;
        VkQueue computeQueue_;
        VkQueue transferQueue_;

        PFN_vkDestroyDevice destroyDevice_;
    };
} // hrsk::graphics::vulkan
