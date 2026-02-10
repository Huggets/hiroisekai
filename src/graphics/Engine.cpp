#include "Engine.hpp"

#include <format>
#include <ProjectMetadata.hpp>

namespace hrsk::graphics {
    Engine::Engine(const bool enableValidationLayers)
        : library_(enableValidationLayers),
          vulkanInstance_(library_),
          vulkanPhysicalDevice_(library_, vulkanInstance_),
          vulkanDevice_(library_, vulkanInstance_, vulkanPhysicalDevice_),
          vulkanCommandPool_(vulkanDevice_),
          vulkanRenderPass_(vulkanDevice_),
          main_window_(std::format("{} {}", ProjectMetadata::name, ProjectMetadata::version).c_str(), 1920, 1080),
          vulkanPipeline_(vulkanDevice_, vulkanRenderPass_, main_window_) {
    }
} // hrsk::graphics
