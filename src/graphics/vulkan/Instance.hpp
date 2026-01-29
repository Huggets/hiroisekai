#pragma once
#include <vector>
#include <vulkan/vulkan.h>
#include "../Library.hpp"

namespace hrsk::graphics::vulkan {
    class Instance {
    public:
        explicit Instance(const Library &library);

        ~Instance() noexcept;

        [[nodiscard]] VkInstance vkInstance() const noexcept {
            return instance_;
        }

    private:
        static void verifyExtensionAvailability(
            const Library &library,
            const std::vector<const char *> &enabledExtensions);

        static void verifyLayerAvailability(
            const Library &library,
            const std::vector<const char *> &enabledLayers);

        static VkBool32 debugUtilsMessenger(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                                            VkDebugUtilsMessageTypeFlagsEXT messageType,
                                            const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
                                            void *pUserData) noexcept;

        void createInstance(const Library &library,
                            const std::vector<const char *> &enabledLayers,
                            const std::vector<const char *> &enabledExtensions,
                            const void *instancePNext);

        VkInstance instance_;
        VkDebugUtilsMessengerEXT debugMessenger_;

        PFN_vkDestroyInstance destroyInstance_;
        PFN_vkDestroyDebugUtilsMessengerEXT destroyDebugUtilsMessenger_;
    };
} // hrsk::graphics::vulkan
