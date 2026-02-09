#include "Queue.hpp"

#include "Device.hpp"

namespace hrsk::graphics::vulkan {
    Queue::Queue(const Device &device, const uint32_t familyIndex, const uint32_t index)
        : queue_(nullptr),
          familyIndex_(familyIndex),
          index_(index) {
        const auto getDeviceQueue = device.getDeviceProcAddr<PFN_vkGetDeviceQueue>("vkGetDeviceQueue");
        getDeviceQueue(device.vkDevice(), familyIndex, index, &queue_);
    }
} // hrsk::graphics::vulkan
