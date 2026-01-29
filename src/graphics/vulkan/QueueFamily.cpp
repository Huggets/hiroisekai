#include "QueueFamily.hpp"

namespace hrsk::graphics::vulkan {
    QueueFamily::QueueFamily() : index_(0),
                                 count_(0) {
    }

    QueueFamily::QueueFamily(const uint32_t index, const uint32_t count) : index_(index),
                                                                           count_(count),
                                                                           priorities_(count, 1.0f) {
    }
} // hrsk::graphics::vulkan
