#pragma once

#include <RHI/Include/i_renderpass.h>
#include <RHI/Vulkan/vulkan_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIRenderPassVulkan)

namespace RHI
{
    class IDevice;

    class RenderPassVulkan : public IRenderPass
    {
            VkRenderPass renderPass;

        public:

            RenderPassVulkan() = default;
            ~RenderPassVulkan() override;

            void BeginRenderPass(ICommandBuffer* commandBuffer, IFramebuffer* framebuffer, ISwapchain* swapchain) override;
            void EndRenderPass(ICommandBuffer* commandBuffer) override;

            void CreateRenderPass(IDevice* _device, ISwapchain* _swapchain) override;
            void DestroyRenderPass(IDevice* _device) override;

            RenderPassVulkan* Get_API_Vulkan() override { return this; }

            VkRenderPass GetVulkanRenderPassHandle() const { return renderPass; }
    };
} // namespace RHI
