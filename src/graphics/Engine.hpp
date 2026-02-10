#pragma once
#include "Library.hpp"
#include "Window.hpp"
#include "vulkan/CommandPool.hpp"
#include "vulkan/Device.hpp"
#include "vulkan/Instance.hpp"
#include "vulkan/PhysicalDevice.hpp"
#include "vulkan/Pipeline.hpp"
#include "vulkan/RenderPass.hpp"

namespace hrsk::graphics {
    class Engine {
    public:
        explicit Engine(bool enableValidationLayers);

    private:
        Library library_;

        vulkan::Instance vulkanInstance_;
        vulkan::PhysicalDevice vulkanPhysicalDevice_;
        vulkan::Device vulkanDevice_;
        vulkan::CommandPool vulkanCommandPool_;
        vulkan::RenderPass vulkanRenderPass_;

        Window main_window_;
        vulkan::Pipeline vulkanPipeline_;
    };
} // hrsk::graphics
