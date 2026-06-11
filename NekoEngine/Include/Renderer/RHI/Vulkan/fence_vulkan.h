#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_fence.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIFenceVulkan)

namespace RHI
{
    class FenceVulkan : public IFence
    {
            VkFence fence = VK_NULL_HANDLE;

        public:

            FenceVulkan()           = default;
            ~FenceVulkan() override = default;

            void CreateFence(IDevice* _device) override;
            void DestroyFence(IDevice* _device) override;
            void WaitForFence(IDevice* _device) override;
            void ResetFence(IDevice* _device) override;

            FenceVulkan* Get_API_Vulkan() override { return this; }

            VkFence GetVulkanFenceHandle() const { return fence; }
    };
} // namespace RHI
