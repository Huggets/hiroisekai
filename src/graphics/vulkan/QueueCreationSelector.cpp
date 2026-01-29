#include "QueueCreationSelector.hpp"

#include <strings.h>

namespace hrsk::graphics::vulkan {
    QueueCreationSelector::QueueCreationSelector(const Library &library, const PhysicalDevice &physicalDevice)
        : library_(library),
          physicalDevice_(physicalDevice) {
        // The goal is to find 3 different queue families (if possible) for graphics, compute and transfer.
        // If that's not possible, we fall back to using the same queue family for multiple purposes.
        // Try as much as possible to keep the graphics queue to this purpose only. Compute and transfer can share a
        // queue family if needed.

        const auto familyProperties = getAllFamilyProperties(library, physicalDevice);

        const FamilyCandidates candidates{
            .graphicsFamilyIndices = getFamilyIndices(familyProperties, VK_QUEUE_GRAPHICS_BIT),
            .computeFamilyIndices = getFamilyIndices(familyProperties, VK_QUEUE_COMPUTE_BIT),
            .transferFamilyIndices = getFamilyIndices(familyProperties, VK_QUEUE_TRANSFER_BIT),
        };
        assert(!candidates.graphicsFamilyIndices.empty() && "No graphics queue family found");
        assert(!candidates.computeFamilyIndices.empty() && "No compute queue family found");
        assert(!candidates.transferFamilyIndices.empty() && "No transfer queue family found");

        selectGraphicsFamily(candidates, familyProperties);
        selectComputeFamily(candidates, familyProperties);
        selectTransferFamily(candidates, familyProperties);
    }

    std::vector<VkDeviceQueueCreateInfo>
    QueueCreationSelector::generateQueueCreateInfos() const noexcept {
        std::vector<VkDeviceQueueCreateInfo> queueInfos;

        // Append the first queue family that is the graphics family
        queueInfos.push_back({
            .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .queueFamilyIndex = graphicsFamily_.index(),
            .queueCount = 1,
            .pQueuePriorities = graphicsFamily_.priorities().data(),
        });

        // If the compute family is different, append it
        if (computeFamily_.index() != graphicsFamily_.index()) {
            queueInfos.push_back({
                .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .queueFamilyIndex = computeFamily_.index(),
                .queueCount = 1,
                .pQueuePriorities = computeFamily_.priorities().data(),
            });
        }

        // If the transfer family is different, append it
        if (transferFamily_.index() != graphicsFamily_.index() &&
            transferFamily_.index() != computeFamily_.index()) {
            queueInfos.push_back({
                .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .queueFamilyIndex = transferFamily_.index(),
                .queueCount = 1,
                .pQueuePriorities = transferFamily_.priorities().data(),
            });
        }

        return queueInfos;
    }

    QueueCreationSelector::FamilyProperties QueueCreationSelector::getAllFamilyProperties(
        const Library &library, const PhysicalDevice &physicalDevice) {
        const auto getPhysicalDeviceQueueFamilyProperties =
                library.getInstanceProcAddr<PFN_vkGetPhysicalDeviceQueueFamilyProperties>(
                    nullptr, "vkGetPhysicalDeviceQueueFamilyProperties");

        uint32_t familyCount(0);
        getPhysicalDeviceQueueFamilyProperties(physicalDevice.vkPhysicalDevice(), &familyCount, nullptr);
        FamilyProperties familyProperties(familyCount);
        getPhysicalDeviceQueueFamilyProperties(physicalDevice.vkPhysicalDevice(), &familyCount,
                                               familyProperties.data());

        return familyProperties;
    }

    QueueCreationSelector::FamilyIndices QueueCreationSelector::getFamilyIndices(
        const FamilyProperties &familyProperties, const VkQueueFlags requiredFlags) {
        FamilyIndices indices;
        for (uint32_t i = 0; i < familyProperties.size(); ++i) {
            if (const auto &properties = familyProperties[i];
                (properties.queueFlags & requiredFlags) == requiredFlags) {
                indices.push_back(i);
            }
        }
        return indices;
    }

    void QueueCreationSelector::selectGraphicsFamily(const FamilyCandidates &candidates,
                                                     const FamilyProperties &familyProperties) {
        // Search a graphics queue that is neither transfer nor compute
        // If not found, just pick the first graphics queue
        bool foundDedicatedGraphicsQueue = false;
        for (const auto &index: candidates.graphicsFamilyIndices) {
            const auto &properties = familyProperties[index];
            const bool isCompute = (properties.queueFlags & VK_QUEUE_COMPUTE_BIT) != 0;
            // ReSharper disable once CppTooWideScopeInitStatement
            const bool isTransfer = (properties.queueFlags & VK_QUEUE_TRANSFER_BIT) != 0;
            if (!isCompute && !isTransfer) {
                graphicsFamily_ = QueueFamily(index, properties.queueCount);
                foundDedicatedGraphicsQueue = true;
                break;
            }
        }
        if (!foundDedicatedGraphicsQueue) {
            graphicsFamily_ = QueueFamily(candidates.graphicsFamilyIndices[0],
                                          familyProperties[candidates.graphicsFamilyIndices[0]].queueCount);
        }
    }

    void QueueCreationSelector::selectComputeFamily(const FamilyCandidates &candidates,
                                                    const FamilyProperties &familyProperties) {
        // Search if there is a compute queue that is not the graphics queue
        // If not found, we will have to share the graphics queue for compute
        bool foundDedicatedComputeQueue = false;
        for (const auto &index: candidates.computeFamilyIndices) {
            if (index != graphicsFamily_.index()) {
                computeFamily_ = QueueFamily(index, familyProperties[index].queueCount);
                foundDedicatedComputeQueue = true;
                break;
            }
        }
        if (!foundDedicatedComputeQueue) {
            computeFamily_ = graphicsFamily_;

            constexpr auto requiredFlags = VK_QUEUE_GRAPHICS_BIT;
            const auto selectedFlags = familyProperties[graphicsFamily_.index()].queueFlags & requiredFlags;
            assert(selectedFlags == requiredFlags && "Selected graphics queue does not support compute");
        }
    }

    void QueueCreationSelector::selectTransferFamily(const FamilyCandidates &candidates,
                                                     const FamilyProperties &familyProperties) {
        // Search if there is a transfer queue that is not the graphics or compute queue
        // If not found, share the same family as compute (which may be the graphics queue)
        bool foundDedicatedTransferQueue = false;
        for (const auto &index: candidates.transferFamilyIndices) {
            if (index != graphicsFamily_.index() && index != computeFamily_.index()) {
                transferFamily_ = QueueFamily(index, familyProperties[index].queueCount);
                foundDedicatedTransferQueue = true;
                break;
            }
        }
        if (!foundDedicatedTransferQueue) {
            transferFamily_ = computeFamily_;

            constexpr auto requiredFlags = VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
            const auto selectedFlags = familyProperties[computeFamily_.index()].queueFlags & requiredFlags;
            assert(selectedFlags == requiredFlags && "Selected compute queue does not support transfer");
        }
    }
} // hrsk::graphics::vulkan
