#include "Engine.hpp"

namespace hrsk::graphics {
    Engine::Engine(const bool enableValidationLayers)
        : library_(enableValidationLayers),
          vulkanInstance_(library_),
          vulkanPhysicalDevice_(library_, vulkanInstance_),
          vulkanDevice_(library_, vulkanInstance_, vulkanPhysicalDevice_),
          vulkanCommandPool_(vulkanDevice_) {
    }
} // hrsk::graphics
