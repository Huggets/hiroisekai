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
                                                           destroyDevice_(nullptr),
                                                           getDeviceProcAddr_(nullptr) {
        const auto createDevice = library.getInstanceProcAddr<PFN_vkCreateDevice>(
            instance.vkInstance(), "vkCreateDevice");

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

        // Device created, now we can retrieve the function pointers for device-level functions
        getDeviceProcAddr_ = library.getInstanceProcAddr<PFN_vkGetDeviceProcAddr>(
            instance.vkInstance(), "vkGetDeviceProcAddr");

        // And use it to retrieve the function pointers for the functions we need

        const auto getDeviceQueue = getDeviceProcAddr<PFN_vkGetDeviceQueue>("vkGetDeviceQueue");
        destroyDevice_ = getDeviceProcAddr<PFN_vkDestroyDevice>("vkDestroyDevice");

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
