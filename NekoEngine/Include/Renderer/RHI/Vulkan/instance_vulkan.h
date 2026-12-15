#pragma once

#include <vector>

#include <RHI/Include/rhi_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIInstanceVulkan)

struct VkInstance_T;
struct VkDebugUtilsMessengerCreateInfoEXT;
struct VkAllocationCallbacks;
struct VkDebugUtilsMessengerEXT_T;
enum VkResult;

namespace RHI
{
    // This class is only vulkan backend, it has not interface
    class InstanceVulkan
    {
            VkInstance_T* instance;

            VkDebugUtilsMessengerEXT_T* debugMessenger;

        public:

            explicit InstanceVulkan(void* _window);
            ~InstanceVulkan();

            VkInstance_T* GetVulkanInstanceHandle() const
            {
                return instance;
            }

        private:

            void SetupDebugMessenger(VkInstance_T* instance);
            void DestroyDebugUtilsMessengerEXT(VkInstance_T* instance, VkDebugUtilsMessengerEXT_T* debugMessenger, const VkAllocationCallbacks* pAllocator);

            VkResult CreateDebugUtilsMessengerEXT(VkInstance_T* instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator,
                                                  VkDebugUtilsMessengerEXT_T** pDebugMessenger);

            std::vector<const char*> GetRequiredExtensions(void* _window);

            bool CheckValidationLayerSupport();
            void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
    };
} // namespace RHI
