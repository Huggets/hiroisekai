#pragma once

#include <vulkan/vulkan.h>

#include "Device.hpp"

namespace hrsk::graphics::vulkan {
    class CommandPool {
    public:
        explicit CommandPool(const Device &device);

        ~CommandPool();

        [[nodiscard]] VkCommandPool vkCommandPool() const {
            return pool_;
        }

    private:
        VkCommandPool pool_;
        const Device &device_;

        PFN_vkDestroyCommandPool destroyCommandPool_;
    };
} // hrsk::graphics::vulkan
