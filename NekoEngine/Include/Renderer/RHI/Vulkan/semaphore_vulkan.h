#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_semaphore.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHISemaphoreVulkan)

namespace RHI
{
    class SemaphoreVulkan : public ISemaphore
    {
            VkSemaphore semaphore = VK_NULL_HANDLE;

            class DeviceVulkan& device;
        public:

            explicit SemaphoreVulkan(DeviceVulkan& _device);
            ~SemaphoreVulkan() override;

            VkSemaphore GetHandle()
            {
                return semaphore;
            }
    };

} // namespace RHI
