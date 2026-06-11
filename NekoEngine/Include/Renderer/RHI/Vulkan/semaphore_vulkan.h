#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_semaphore.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHISemaphoreVulkan)

namespace RHI
{
    class SemaphoreVulkan : public ISemaphore
    {
            VkSemaphore semaphore = VK_NULL_HANDLE;

        public:

            SemaphoreVulkan()           = default;
            ~SemaphoreVulkan() override = default;

            void CreateSemaphoreA(IDevice* _device) override;
            void DestroySemaphore(IDevice* _device) override;

            SemaphoreVulkan* Get_API_Vulkan() override { return this; }

            VkSemaphore* GetVulkanSemaphoreHandle() { return &semaphore; }
    };

} // namespace RHI
