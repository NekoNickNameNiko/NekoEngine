#pragma once

#include <vector>

#include <RHI/Vulkan/vulkan_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogInstanceVulkan)

namespace RHI
{
    // This class is only vulkan backend, it has not interface
    class InstanceVulkan
    {
            VkInstance instance;

            VkDebugUtilsMessengerEXT debugMessenger;

        public:

            explicit InstanceVulkan(void* _window);
            ~InstanceVulkan();

            VkInstance GetVulkanInstanceHandle() const 
            { 
                return instance; 
            }

        private:

            void SetupDebugMessenger(VkInstance instance);
            void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator);

            static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType,
                                                                const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData);
            VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator,
                                                  VkDebugUtilsMessengerEXT* pDebugMessenger);

            std::vector<const char*> GetRequiredExtensions(void* _window);

            bool CheckValidationLayerSupport();
            void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
    };
} // namespace RHI
