#include <format>

#include "Logger.hpp"
#include "ProjectMetadata.hpp"
#include "graphics/Engine.hpp"
#include "graphics/vulkan/exception/VulkanException.hpp"

int main() {
    hrsk::Logger::logInfo(std::format("{} version {}", hrsk::ProjectMetadata::name, hrsk::ProjectMetadata::version));

    try {
#if ENABLE_VALIDATION_LAYERS
        constexpr bool enableValidationLayers = true;
#else
        constexpr bool enableValidationLayers = false;
#endif

        const hrsk::graphics::Engine graphics_engine(enableValidationLayers);
    } catch (const hrsk::graphics::vulkan::VulkanException &e) {
        hrsk::Logger::logError(std::format("Vulkan error: {}", e.what()));
    } catch (const std::exception &e) {
        hrsk::Logger::logError(std::format("Error: {}", e.what()));
    }

    return 0;
}
