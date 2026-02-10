#include "CommandPool.hpp"

#include "../../Logger.hpp"

namespace hrsk::graphics::vulkan {
    CommandPool::CommandPool(const Device &device)
        : pool_(nullptr),
          device_(device),
          destroyCommandPool_(device.getDeviceProcAddr<PFN_vkDestroyCommandPool>("vkDestroyCommandPool")) {
        const auto createCommandPool = device.getDeviceProcAddr<PFN_vkCreateCommandPool>("vkCreateCommandPool");

        const VkCommandPoolCreateInfo createInfo{
            .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .queueFamilyIndex = device.graphicsQueue().familyIndex()
        };

        if (createCommandPool(device.vkDevice(), &createInfo, nullptr, &pool_) != VK_SUCCESS) {
            throw VulkanException("failed to create command pool");
        }

        Logger::logDebug("Vulkan command pool created successfully");
    }

    CommandPool::~CommandPool() {
        if (pool_ != nullptr) {
            assert(destroyCommandPool_ != nullptr);
            destroyCommandPool_(device_.vkDevice(), pool_, nullptr);
        }
    }
} // hrsk::graphics::vulkan
