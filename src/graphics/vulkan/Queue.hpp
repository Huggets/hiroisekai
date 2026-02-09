#pragma once

#include <vulkan/vulkan.h>

namespace hrsk::graphics::vulkan {
    class Device;

    class Queue {
    public:
        Queue() = default;

        explicit Queue(const Device &device, uint32_t familyIndex, uint32_t index);

        [[nodiscard]] VkQueue get() const {
            return queue_;
        }

    private:
        VkQueue queue_;
        uint32_t familyIndex_;
        uint32_t index_;
    };
} // hrsk::graphics::vulkan
