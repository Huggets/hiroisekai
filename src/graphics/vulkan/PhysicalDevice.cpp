#include "PhysicalDevice.hpp"

#include <format>
#include <vector>

#include "../../Logger.hpp"

namespace hrsk::graphics::vulkan {
    PhysicalDevice::PhysicalDevice(const Library &library, const Instance &instance) : physicalDevice_(nullptr) {
        const auto devices = retrievePhysicalDevices(library, instance);
        selectPhysicalDevice(library, instance, devices);
    }

    std::vector<VkPhysicalDevice> PhysicalDevice::retrievePhysicalDevices(const Library &library,
                                                                          const Instance &instance) {
        const auto enumeratePhysicalDevices = library.getInstanceProcAddr<PFN_vkEnumeratePhysicalDevices>(
            instance.vkInstance(), "vkEnumeratePhysicalDevices");

        uint32_t deviceCount = 0;
        assert(enumeratePhysicalDevices(instance.vkInstance(), &deviceCount, nullptr) == VK_SUCCESS);
        if (deviceCount == 0) {
            throw VulkanException("failed to find GPUs with Vulkan support");
        }

        std::vector<VkPhysicalDevice> devices(deviceCount);
        assert(enumeratePhysicalDevices(instance.vkInstance(), &deviceCount, devices.data()) == VK_SUCCESS);

        return devices;
    }

    void PhysicalDevice::selectPhysicalDevice(const Library &library, const Instance &instance,
                                              const std::vector<VkPhysicalDevice> &physicalDevices) {
        // Select a discrete gpu if there is one, otherwise select the first one
        const auto getPhysicalDeviceProperties =
                library.getInstanceProcAddr<PFN_vkGetPhysicalDeviceProperties>(
                    instance.vkInstance(), "vkGetPhysicalDeviceProperties");

        bool discreteGpuFound = false;
        for (const auto physicalDevice: physicalDevices) {
            VkPhysicalDeviceProperties deviceProperties;
            getPhysicalDeviceProperties(physicalDevice, &deviceProperties);
            if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
                physicalDevice_ = physicalDevice;
                discreteGpuFound = true;
                break;
            }
        }

        if (!discreteGpuFound) {
            // If no discrete gpu found, select the first graphics capable device
            physicalDevice_ = physicalDevices[0];
        }

        // Log selected device name
        VkPhysicalDeviceProperties selectedDeviceProperties;
        getPhysicalDeviceProperties(physicalDevice_, &selectedDeviceProperties);
        Logger::logDebug(std::format("Selected physical device: {}", selectedDeviceProperties.deviceName));
    }
} // hrsk::graphics::vulkan
