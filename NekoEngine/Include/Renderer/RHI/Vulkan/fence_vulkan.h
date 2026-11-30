#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_fence.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIFenceVulkan)

namespace RHI
{
    class FenceVulkan : public IFence
    {
            VkFence fence = VK_NULL_HANDLE;

            class DeviceVulkan& device;

        public:

            explicit FenceVulkan(class DeviceVulkan& _device, bool _signaled = true);
            ~FenceVulkan() override;
            void WaitForFence() override;
            void ResetFence() override;

            VkFence GetVulkanFenceHandle() const
            {
                return fence;
            }
    };
} // namespace RHI
