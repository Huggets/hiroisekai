#pragma once

#include <vulkan/vulkan.h>

#include "Device.hpp"

namespace hrsk::graphics::vulkan {
    class RenderPass {
    public:
        explicit RenderPass(const Device &device);

        ~RenderPass();

        [[nodiscard]] VkRenderPass vkRenderPass() const {
            return render_pass_;
        }

    private:
        VkRenderPass render_pass_;

        const Device &device_;

        PFN_vkDestroyRenderPass destroyRenderPass_;
    };
} // hrsk::graphics::vulkan
