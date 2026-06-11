#pragma once

#include <RHI/Include/i_surface.h>
#include <RHI/Vulkan/vulkan_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogSurfaceVulkan)

namespace RHI
{
    class SurfaceVulkan : public ISurface
    {
            VkSurfaceKHR surface = VK_NULL_HANDLE;

        public:

            SurfaceVulkan() = default;
            ~SurfaceVulkan() override;
            void CreateSurface(IInstance* _instance, void* _window) override;
            void DestroySurface(IInstance* _instance) override;

            VkSurfaceKHR GetVulkanSurfaceHandle() const { return surface; }

            virtual SurfaceVulkan* Get_API_Vulkan() { return this; }
    };
} // namespace RHI
