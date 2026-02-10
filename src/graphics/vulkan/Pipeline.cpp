#include "Pipeline.hpp"

#include <format>
#include <fstream>

namespace hrsk::graphics::vulkan {
    Pipeline::Pipeline(const Device &device, const RenderPass &renderPass, const Window &window)
        : pipeline_(VK_NULL_HANDLE), layout_(VK_NULL_HANDLE), device(device),
          destroyPipeline_(device.getDeviceProcAddr<PFN_vkDestroyPipeline>("vkDestroyPipeline")),
          destroyLayout_(device.getDeviceProcAddr<PFN_vkDestroyPipelineLayout>("vkDestroyPipelineLayout")) {
        constexpr VkPipelineLayoutCreateInfo layoutCreateInfo{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
            .setLayoutCount = 0,
            .pSetLayouts = nullptr,
            .pushConstantRangeCount = 0,
            .pPushConstantRanges = nullptr,
        };

        const auto createPipelineLayout = device.getDeviceProcAddr<
            PFN_vkCreatePipelineLayout>("vkCreatePipelineLayout");
        if (createPipelineLayout(device.vkDevice(), &layoutCreateInfo, nullptr, &layout_) != VK_SUCCESS) {
            throw VulkanException("failed to create pipeline layout");
        }

        // Load SPIR-V shader
        auto shaderPath = "shaders/shader.vert.spv";
        std::ifstream file(shaderPath, std::ios::ate | std::ios::binary);
        if (!file.is_open()) {
            // TODO find another way to destroy layout. It shouldn't be done when throwing an exception
            destroyLayout_(device.vkDevice(), layout_, nullptr);
            throw VulkanException(std::format("failed to open `{}`", shaderPath).c_str());
        }
        const auto fileSize = file.tellg();
        std::vector<char> buffer(fileSize);
        file.seekg(0);
        file.read(buffer.data(), fileSize);
        file.close();

        // Create shader module
        const VkShaderModuleCreateInfo shaderModuleCreateInfo{
            .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
            .codeSize = buffer.size(),
            .pCode = reinterpret_cast<const uint32_t *>(buffer.data()),
        };
        VkShaderModule shaderModule;
        const auto createShaderModule =
                device.getDeviceProcAddr<PFN_vkCreateShaderModule>("vkCreateShaderModule");
        if (createShaderModule(device.vkDevice(), &shaderModuleCreateInfo, nullptr, &shaderModule) != VK_SUCCESS) {
            throw VulkanException("failed to create shader module");
        }

        const VkPipelineShaderStageCreateInfo shaderStageCreateInfo{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .stage = VK_SHADER_STAGE_VERTEX_BIT,
            .module = shaderModule,
            .pName = "main",
        };
        constexpr VkPipelineVertexInputStateCreateInfo vertexInputInfo{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            .vertexBindingDescriptionCount = 0,
            .pVertexBindingDescriptions = nullptr,
            .vertexAttributeDescriptionCount = 0,
            .pVertexAttributeDescriptions = nullptr,
        };
        constexpr VkPipelineInputAssemblyStateCreateInfo inputAssemblyState{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
            .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            .primitiveRestartEnable = VK_FALSE,
        };

        int width, height;
        window.getSize(width, height);
        const VkViewport viewport{
            .x = 0.0f,
            .y = 0.0f,
            .width = static_cast<float>(width),
            .height = static_cast<float>(height),
            .minDepth = 0.0f,
            .maxDepth = 1.0f,
        };
        const VkRect2D scissor{
            .offset = {0, 0},
            .extent = {
                .width = static_cast<uint32_t>(width),
                .height = static_cast<uint32_t>(height),
            },
        };
        const VkPipelineViewportStateCreateInfo viewportState{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
            .viewportCount = 1,
            .pViewports = &viewport,
            .scissorCount = 1,
            .pScissors = &scissor,
        };
        constexpr VkPipelineRasterizationStateCreateInfo rasterizationState{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            .depthClampEnable = VK_FALSE,
            .rasterizerDiscardEnable = VK_FALSE,
            .polygonMode = VK_POLYGON_MODE_FILL,
            .cullMode = VK_CULL_MODE_BACK_BIT,
            .frontFace = VK_FRONT_FACE_CLOCKWISE,
            .depthBiasEnable = VK_FALSE,
            .lineWidth = 1.0f,
        };
        constexpr VkPipelineMultisampleStateCreateInfo multisampleState{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
        };

        const VkGraphicsPipelineCreateInfo pipelineCreateInfo{
            .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
            .stageCount = 1,
            .pStages = &shaderStageCreateInfo,
            .pVertexInputState = &vertexInputInfo,
            .pInputAssemblyState = &inputAssemblyState,
            .pViewportState = &viewportState,
            .pRasterizationState = &rasterizationState,
            .pMultisampleState = &multisampleState,
            .pDepthStencilState = nullptr,
            .pColorBlendState = nullptr,
            .pDynamicState = nullptr,
            .layout = layout_,
            .renderPass = renderPass.vkRenderPass(),
            .subpass = 0,
        };

        const auto createGraphicsPipelines = device.getDeviceProcAddr<PFN_vkCreateGraphicsPipelines>(
            "vkCreateGraphicsPipelines");

        if (createGraphicsPipelines(device.vkDevice(), VK_NULL_HANDLE, 1, &pipelineCreateInfo, nullptr, &pipeline_) !=
            VK_SUCCESS) {
            throw VulkanException("failed to create graphics pipeline");
        }

        const auto destroyShaderModule = device.getDeviceProcAddr<PFN_vkDestroyShaderModule>("vkDestroyShaderModule");
        destroyShaderModule(device.vkDevice(), shaderModule, nullptr);
    }

    Pipeline::~Pipeline() noexcept {
        if (pipeline_ != nullptr) {
            assert(destroyPipeline_ != nullptr);
            destroyPipeline_(device.vkDevice(), pipeline_, nullptr);
        }

        if (layout_ != nullptr) {
            assert(destroyLayout_ != nullptr);
            destroyLayout_(device.vkDevice(), layout_, nullptr);
        }
    }
} // hrsk::graphics::vulkan
