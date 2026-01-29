#pragma once

#include <cstdint>
#include <vector>

namespace hrsk::graphics::vulkan {
    class QueueFamily {
    public:
        QueueFamily();

        QueueFamily(uint32_t index, uint32_t count);

        [[nodiscard]] uint32_t index() const noexcept {
            return index_;
        }

        [[nodiscard]] uint32_t count() const noexcept {
            return count_;
        }

        [[nodiscard]] const std::vector<float> &priorities() const noexcept {
            return priorities_;
        }

    private:
        uint32_t index_;
        uint32_t count_;
        std::vector<float> priorities_;
    };
} // hrsk::graphics::vulkan
