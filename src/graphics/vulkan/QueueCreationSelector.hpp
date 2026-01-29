#pragma once

#include <vector>
#include <vulkan/vulkan.h>

#include "PhysicalDevice.hpp"
#include "QueueFamily.hpp"
#include "../Library.hpp"

namespace hrsk::graphics::vulkan {
    class QueueCreationSelector {
    public:
        explicit QueueCreationSelector(const Library &library, const PhysicalDevice &physicalDevice);

        [[nodiscard]] const QueueFamily &graphicsFamily() const noexcept {
            return graphicsFamily_;
        }

        [[nodiscard]] const QueueFamily &computeFamily() const noexcept {
            return computeFamily_;
        }

        [[nodiscard]] const QueueFamily &transferFamily() const noexcept {
            return transferFamily_;
        }

        [[nodiscard]] std::vector<VkDeviceQueueCreateInfo> generateQueueCreateInfos() const noexcept;

    private:
        using FamilyIndices = std::vector<uint32_t>;
        using FamilyProperties = std::vector<VkQueueFamilyProperties>;

        struct FamilyCandidates {
            FamilyIndices graphicsFamilyIndices;
            FamilyIndices computeFamilyIndices;
            FamilyIndices transferFamilyIndices;
        };

        [[nodiscard]] static FamilyProperties getAllFamilyProperties(const Library &library,
                                                                     const PhysicalDevice &physicalDevice);

        [[nodiscard]] static FamilyIndices getFamilyIndices(const FamilyProperties &familyProperties,
                                                            VkQueueFlags requiredFlags);

        void selectGraphicsFamily(const FamilyCandidates &candidates, const FamilyProperties &familyProperties);

        void selectComputeFamily(const FamilyCandidates &candidates, const FamilyProperties &familyProperties);

        void selectTransferFamily(const FamilyCandidates &candidates, const FamilyProperties &familyProperties);

        const Library &library_;
        const PhysicalDevice &physicalDevice_;

        QueueFamily graphicsFamily_;
        QueueFamily computeFamily_;
        QueueFamily transferFamily_;
    };
} // hrsk::graphics::vulkan
