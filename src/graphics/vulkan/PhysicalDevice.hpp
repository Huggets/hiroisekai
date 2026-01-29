#pragma once

#include <vulkan/vulkan.h>

#include "Instance.hpp"

namespace hrsk::graphics::vulkan {
    class PhysicalDevice {
    public:
        PhysicalDevice(const Library &library, const Instance &instance);

        [[nodiscard]] VkPhysicalDevice vkPhysicalDevice() const noexcept {
            return physicalDevice_;
        }

    private:
        [[nodiscard]] static std::vector<VkPhysicalDevice> retrievePhysicalDevices(const Library &library, const Instance &instance);

        void selectPhysicalDevice(const Library &library, const Instance &instance,
                                  const std::vector<VkPhysicalDevice> &physicalDevices);

        VkPhysicalDevice physicalDevice_;
    };
} // hrsk::graphics::vulkan
