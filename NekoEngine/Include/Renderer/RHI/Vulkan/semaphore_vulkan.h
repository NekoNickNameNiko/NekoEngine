#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_semaphore.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHISemaphoreVulkan)

struct VkSemaphore_T;

namespace RHI
{
    class SemaphoreVulkan : public ISemaphore
    {
            VkSemaphore_T* semaphore = nullptr;

            class DeviceVulkan& device;

        public:

            explicit SemaphoreVulkan(DeviceVulkan& _device);
            ~SemaphoreVulkan() override;

            VkSemaphore_T* GetHandle()
            {
                return semaphore;
            }
    };

} // namespace RHI
