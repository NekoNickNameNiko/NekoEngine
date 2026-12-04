#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_fence.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIFenceVulkan)

struct VkFence_T;

namespace RHI
{
    class FenceVulkan : public IFence
    {
            VkFence_T* fence = nullptr;

            class DeviceVulkan& device;

        public:

            explicit FenceVulkan(class DeviceVulkan& _device, bool _signaled = true);
            ~FenceVulkan() override;
            void WaitForFence() override;
            void ResetFence() override;

            VkFence_T* GetVulkanFenceHandle() const
            {
                return fence;
            }
    };
} // namespace RHI
