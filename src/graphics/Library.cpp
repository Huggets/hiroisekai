#include "Library.hpp"

#include <format>
#include <GLFW/glfw3.h>

#include "RequirementException.hpp"
#include "../Logger.hpp"
#include "vulkan/exception/VulkanException.hpp"

namespace hrsk::graphics {
    Library::Library(const bool enableValidationLayers) : glfwInitialized_(false),
                                                          enableValidationLayers_(enableValidationLayers),
                                                          getInstanceProcAddr_(nullptr) {
        if (!glfwInit()) {
            const char *reason;
            const char *description;

            switch (glfwGetError(&description)) {
                case GLFW_PLATFORM_UNAVAILABLE:
                    reason = "no compatible platform found";
                    break;
                case GLFW_PLATFORM_ERROR:
                    reason = "platform error";
                    break;
                default:
                    reason = "unknown error";
            }

            if (!description) {
                description = "no description";
            }

            const auto message = std::format("could not initialize glfw: {}: \"{}\"", reason, description);
            throw RequirementException(message.c_str());
        }

        Logger::logInfo(std::format("Using GLFW {}", glfwGetVersionString()));
        glfwInitialized_ = true;

        if (!glfwVulkanSupported()) {
            throw vulkan::VulkanException("vulkan is not supported");
        }

        getInstanceProcAddr_ = glfwGetInstanceProcAddress;
        if (!getInstanceProcAddr_) {
            throw vulkan::VulkanException("could not get vkGetInstanceProcAddr even though vulkan is supported");
        }

        // Tell GLFW not to create an OpenGL context, since we will be using Vulkan.
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    }

    Library::~Library() noexcept {
        if (glfwInitialized_) {
            glfwTerminate();
        }
    }
} // namespace hrsk::graphics
