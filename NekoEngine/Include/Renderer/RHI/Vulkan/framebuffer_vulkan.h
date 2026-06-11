#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_frame_buffer.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIFramebufferVulkan)

namespace RHI
{
    class FramebufferVulkan : public IFramebuffer
    {
            VkFramebuffer framebuffer;

        public:

            FramebufferVulkan() = default;
            ~FramebufferVulkan() override;

            void CreateFrameBuffer(IDevice* _device, ISwapchain* _swapchain, IRenderPass* _renderpass, uint32_t imageIndex) override;
            void DestroyFrameBuffer(IDevice* _device) override;

            VkFramebuffer& GetVulkanFramebuffer() { return framebuffer; }

            FramebufferVulkan* Get_API_Vulkan() override { return this; }
    };
}