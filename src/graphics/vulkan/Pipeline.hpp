#pragma once

#include <vulkan/vulkan.h>
#include "Device.hpp"
#include "RenderPass.hpp"
#include "../Window.hpp"

namespace hrsk::graphics::vulkan {
    class Pipeline {
    public:
        explicit Pipeline(const Device &device, const RenderPass &renderPass, const Window &window);

        ~Pipeline() noexcept;

    private:
        VkPipeline pipeline_;
        VkPipelineLayout layout_;

        const Device &device;

        PFN_vkDestroyPipeline destroyPipeline_;
        PFN_vkDestroyPipelineLayout destroyLayout_;
    };
} // hrsk::graphics::vulkan