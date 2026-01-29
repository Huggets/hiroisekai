#include "Instance.hpp"

#include <cassert>
#include <cstring>
#include <vector>
#include <format>
#include <ProjectMetadata.hpp>
#include <GLFW/glfw3.h>

#include "../Library.hpp"
#include "../../Logger.hpp"

namespace hrsk::graphics::vulkan {
    Instance::Instance(const Library &library) : instance_(nullptr),
                                                 debugMessenger_(nullptr),
                                                 destroyInstance_(nullptr),
                                                 destroyDebugUtilsMessenger_(nullptr) {
        std::vector<const char *> enabledExtensions;
        std::vector<const char *> enabledLayers;
        const void *instancePNext = nullptr;


        uint32_t glfwExtensionCount;
        const char **glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

        if (!glfwExtensions) {
            throw VulkanException("could not get required instance extensions from GLFW");
        }

        enabledExtensions.insert(
            enabledExtensions.end(),
            glfwExtensions,
            glfwExtensions + glfwExtensionCount);

        constexpr VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
            .pNext = nullptr,
            .flags = 0,
            .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                               VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
            .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                           VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                           VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
            .pfnUserCallback = debugUtilsMessenger,
            .pUserData = nullptr
        };

        // Activate validation layers if the option is enabled
        if (library.validationLayersEnabled()) {
            enabledExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
            enabledLayers.push_back("VK_LAYER_KHRONOS_validation");
            instancePNext = &debugCreateInfo;
        }

        verifyExtensionAvailability(library, enabledExtensions);
        verifyLayerAvailability(library, enabledLayers);

        createInstance(library, enabledLayers, enabledExtensions, instancePNext);

        Logger::logDebug("Vulkan instance created successfully with the following extensions:");
        for (const auto &extension: enabledExtensions) {
            Logger::logDebug(std::format("  - {}", extension));
        }
        Logger::logDebug("And the following layers:");
        for (const auto &layer: enabledLayers) {
            Logger::logDebug(std::format("  - {}", layer));
        }

        if (library.validationLayersEnabled()) {
            // Create the debug messenger if validation layers are enabled
            destroyDebugUtilsMessenger_ = library.getInstanceProcAddr<PFN_vkDestroyDebugUtilsMessengerEXT>(
                instance_, "vkDestroyDebugUtilsMessengerEXT");
            const auto createDebugUtilsMessenger = library.getInstanceProcAddr<PFN_vkCreateDebugUtilsMessengerEXT>(
                instance_, "vkCreateDebugUtilsMessengerEXT");
            createDebugUtilsMessenger(instance_, &debugCreateInfo, nullptr, &debugMessenger_);
        }
    }

    Instance::~Instance() noexcept {
        if (debugMessenger_ != nullptr) {
            assert(destroyDebugUtilsMessenger_ != nullptr);
            destroyDebugUtilsMessenger_(instance_, debugMessenger_, nullptr);
        }

        if (instance_ != nullptr) {
            assert(destroyInstance_ != nullptr);
            destroyInstance_(instance_, nullptr);
        }
    }

    void Instance::verifyExtensionAvailability(const Library &library,
                                               const std::vector<const char *> &enabledExtensions) {
        if (!enabledExtensions.empty()) {
            const auto enumerateInstanceExtensionProperties = library.getInstanceProcAddr<
                PFN_vkEnumerateInstanceExtensionProperties>(
                nullptr, "vkEnumerateInstanceExtensionProperties");
            uint32_t availableExtensionCount;
            assert(enumerateInstanceExtensionProperties(
                nullptr, &availableExtensionCount, nullptr) == VK_SUCCESS);

            std::vector<VkExtensionProperties> availableExtensions(availableExtensionCount);
            assert(enumerateInstanceExtensionProperties(
                nullptr, &availableExtensionCount, availableExtensions.data()) == VK_SUCCESS);

            for (const auto &extensionName: enabledExtensions) {
                bool extensionFound = false;

                for (const auto &[name, _]: availableExtensions) {
                    if (std::strcmp(extensionName, name) == 0) {
                        extensionFound = true;
                        break;
                    }
                }

                if (!extensionFound) {
                    throw VulkanException(
                        std::format("requested Vulkan extension '{}' is not available", extensionName).c_str());
                }
            }
        }
    }

    void Instance::verifyLayerAvailability(const Library &library,
                                           const std::vector<const char *> &enabledLayers) {
        if (!enabledLayers.empty()) {
            const auto enumerateInstanceLayerProperties = library.getInstanceProcAddr<
                PFN_vkEnumerateInstanceLayerProperties>(
                nullptr, "vkEnumerateInstanceLayerProperties");
            uint32_t availableLayerCount;
            assert(enumerateInstanceLayerProperties(&availableLayerCount, nullptr) == VK_SUCCESS);

            std::vector<VkLayerProperties> availableLayers(availableLayerCount);
            assert(enumerateInstanceLayerProperties(&availableLayerCount, availableLayers.data()) == VK_SUCCESS);

            for (const auto &layerName: enabledLayers) {
                bool layerFound = false;

                for (const auto &layerProperties: availableLayers) {
                    if (std::strcmp(layerName, layerProperties.layerName) == 0) {
                        layerFound = true;
                        break;
                    }
                }

                if (!layerFound) {
                    throw VulkanException(
                        std::format("requested Vulkan layer '{}' is not available", layerName).c_str());
                }
            }
        }
    }

    VkBool32 Instance::debugUtilsMessenger(
        [[maybe_unused]] const VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        [[maybe_unused]] const VkDebugUtilsMessageTypeFlagsEXT messageType,
        [[maybe_unused]] const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
        [[maybe_unused]] void *pUserData) noexcept {
        const std::string message = pCallbackData->pMessage;
        std::string tag = "Validation Layer ";
        switch (messageType) {
            case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
                tag += "(GENERAL)";
                break;
            case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
                tag += "(VALIDATION)";
                break;
            case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
                tag += "(PERFORMANCE)";
                break;
            default:
                tag += "(UNKNOWN)";
        }

        switch (messageSeverity) {
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
                Logger::logVerbose(message, tag);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
                Logger::logWarning(message, tag);
                break;
            case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
                Logger::logError(message, tag);
                break;
            default:
                Logger::logDebug(message, tag);
        }
        return VK_FALSE;
    }

    void Instance::createInstance(const Library &library,
                                  const std::vector<const char *> &enabledLayers,
                                  const std::vector<const char *> &enabledExtensions,
                                  const void *instancePNext) {
        constexpr VkApplicationInfo appInfo = {
            .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
            .pNext = nullptr,
            .pApplicationName = "Hiroisekai",
            .applicationVersion = VK_MAKE_VERSION(ProjectMetadata::version_major,
                                                  ProjectMetadata::version_minor, ProjectMetadata::version_patch),
            .pEngineName = nullptr,
            .engineVersion = 0,
            .apiVersion = VK_API_VERSION_1_0
        };
        const VkInstanceCreateInfo createInfo = {
            .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
            .pNext = instancePNext,
            .flags = 0,
            .pApplicationInfo = &appInfo,
            .enabledLayerCount = static_cast<uint32_t>(enabledLayers.size()),
            .ppEnabledLayerNames = enabledLayers.data(),
            .enabledExtensionCount = static_cast<uint32_t>(enabledExtensions.size()),
            .ppEnabledExtensionNames = enabledExtensions.data()
        };

        // Create the Vulkan instance and load the destroy function pointer
        destroyInstance_ = library.getInstanceProcAddr<PFN_vkDestroyInstance>(nullptr, "vkDestroyInstance");

        assert(library.getInstanceProcAddr<PFN_vkCreateInstance>(nullptr, "vkCreateInstance")
            (&createInfo, nullptr, &instance_) == VK_SUCCESS);
    }
} // hrsk::graphics::vulkan
