#include "RenderPass.hpp"

namespace hrsk {
    graphics::vulkan::RenderPass::RenderPass(const Device &device)
        : render_pass_(VK_NULL_HANDLE), device_(device),
          destroyRenderPass_(device.getDeviceProcAddr<PFN_vkDestroyRenderPass>("vkDestroyRenderPass")) {
        const auto createRenderPass = device.getDeviceProcAddr<PFN_vkCreateRenderPass>("vkCreateRenderPass");

        constexpr VkSubpassDescription subpass{
            .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        };

        const VkRenderPassCreateInfo renderPassInfo{
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
            .attachmentCount = 0,
            .pAttachments = nullptr,
            .subpassCount = 1,
            .pSubpasses = &subpass
        };

        if (createRenderPass(device.vkDevice(), &renderPassInfo, nullptr, &render_pass_) != VK_SUCCESS) {
            throw VulkanException("failed to create render pass");
        }
    }

    graphics::vulkan::RenderPass::~RenderPass() {
        if (render_pass_ != nullptr) {
            assert(destroyRenderPass_ != nullptr);
            destroyRenderPass_(device_.vkDevice(), render_pass_, nullptr);
        }
    }
} // hrsk
