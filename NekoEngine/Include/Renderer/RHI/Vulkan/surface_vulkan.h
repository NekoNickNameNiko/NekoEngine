#pragma once

#include <RHI/Vulkan/vulkan_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogSurfaceVulkan)

namespace RHI
{
    class SurfaceVulkan
    {
            VkSurfaceKHR surface = VK_NULL_HANDLE;

            class InstanceVulkan& instance;
        public:

            explicit SurfaceVulkan(class InstanceVulkan& _instance, void* _window);
            ~SurfaceVulkan();

            VkSurfaceKHR GetVulkanSurfaceHandle() const { return surface; }
            virtual SurfaceVulkan* Get_API_Vulkan() { return this; }
    };
} // namespace RHI
