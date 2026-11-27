#pragma once

#include <vector>

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_instance.h>

DECLARE_LOG_CATEGORY_EXTERN(LogInstanceVulkan)

namespace RHI
{
    class InstanceVulkan : public IInstance
    {
            VkInstance instance;

            VkDebugUtilsMessengerEXT debugMessenger;

        public:

            virtual ~InstanceVulkan() = default;
            void CreateInstance(void* _window) override;
            void DestroyInstance() override;

            VkInstance GetVulkanInstanceHandle() const { return instance; }

            InstanceVulkan* Get_API_Vulkan() override { return this; }

        private:

            void SetupDebugMessenger(VkInstance instance);
            void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator);

            static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
                VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData);
            VkResult CreateDebugUtilsMessengerEXT(
                VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger);

            std::vector<const char*> GetRequiredExtensions(void* _window);

            bool CheckValidationLayerSupport();
            void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
    };
} // namespace RHI
