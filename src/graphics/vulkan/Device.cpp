#include "Device.hpp"

#include <cassert>

#include "QueueCreationSelector.hpp"
#include "exception/VulkanException.hpp"
#include "../../Logger.hpp"

namespace hrsk::graphics::vulkan {
    Device::Device(const Library &library,
                   const Instance &instance,
                   const PhysicalDevice &physicalDevice) : device_(nullptr),
                                                           graphicsQueue_(nullptr),
                                                           computeQueue_(nullptr),
                                                           transferQueue_(nullptr),
                                                           destroyDevice_(nullptr) {
        destroyDevice_ = library.getInstanceProcAddr<PFN_vkDestroyDevice>(instance.vkInstance(), "vkDestroyDevice");
        const auto createDevice = library.getInstanceProcAddr<PFN_vkCreateDevice>(
            instance.vkInstance(), "vkCreateDevice");
        const auto getDeviceQueue = library.getInstanceProcAddr<PFN_vkGetDeviceQueue>(
            instance.vkInstance(), "vkGetDeviceQueue");

        const auto queueCreationSelector = QueueCreationSelector(library, physicalDevice);
        const auto queueInfos = queueCreationSelector.generateQueueCreateInfos();

        const VkDeviceCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .queueCreateInfoCount = static_cast<uint32_t>(queueInfos.size()),
            .pQueueCreateInfos = queueInfos.data(),
            .enabledLayerCount = 0,
            .ppEnabledLayerNames = nullptr,
            .enabledExtensionCount = 0,
            .ppEnabledExtensionNames = nullptr,
            .pEnabledFeatures = nullptr,
        };
        if (createDevice(physicalDevice.vkPhysicalDevice(), &createInfo, nullptr, &device_) != VK_SUCCESS) {
            throw VulkanException("failed to create device");
        }

        // Retrieve the queues
        getDeviceQueue(device_, queueCreationSelector.graphicsFamily().index(), 0, &graphicsQueue_);
        getDeviceQueue(device_, queueCreationSelector.computeFamily().index(), 0, &computeQueue_);
        getDeviceQueue(device_, queueCreationSelector.transferFamily().index(), 0, &transferQueue_);

        Logger::logDebug("Vulkan logical device created successfully");
    }

    Device::~Device() noexcept {
        if (device_ != nullptr) {
            assert(destroyDevice_ != nullptr);
            destroyDevice_(device_, nullptr);
        }
    }
} // hrsk::graphics::vulkan
