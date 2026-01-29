#pragma once
#include "Library.hpp"
#include "vulkan/Device.hpp"
#include "vulkan/Instance.hpp"
#include "vulkan/PhysicalDevice.hpp"

namespace hrsk::graphics {
    class Engine {
    public:
        explicit Engine(bool enableValidationLayers);

    private:
        Library library_;
        vulkan::Instance vulkanInstance_;
        vulkan::PhysicalDevice vulkanPhysicalDevice_;
        vulkan::Device vulkanDevice_;
    };
} // hrsk::graphics
