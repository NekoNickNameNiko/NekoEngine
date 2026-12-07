#pragma once

#include <RHI/Include/rhi_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHISurfaceVulkan)

struct VkSurfaceKHR_T;
namespace RHI
{
    class SurfaceVulkan
    {
        VkSurfaceKHR_T* surface = nullptr;

            class InstanceVulkan& instance;
        public:

            explicit SurfaceVulkan(class InstanceVulkan& _instance, void* _window);
            ~SurfaceVulkan();

            VkSurfaceKHR_T* GetHandle() const { return surface; }
            virtual SurfaceVulkan* Get_API_Vulkan() { return this; }
    };
} // namespace RHI
