#pragma once

#include <vulkan/vulkan.h>

namespace hrsk::graphics::vulkan {
    class Device;

    class Queue {
    public:
        Queue() = default;

        explicit Queue(const Device &device, uint32_t familyIndex, uint32_t index);

        [[nodiscard]] VkQueue vkQueue() const {
            return queue_;
        }

        [[nodiscard]] uint32_t familyIndex() const {
            return familyIndex_;
        }

        [[nodiscard]] uint32_t index() const {
            return index_;
        }

    private:
        VkQueue queue_;
        uint32_t familyIndex_;
        uint32_t index_;
    };
} // hrsk::graphics::vulkan
