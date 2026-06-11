#pragma once

namespace RHI
{
    class RenderPassVulkan;
    class ICommandBuffer;
    class IFramebuffer;
    class ISwapchain;
    class IDevice;

    class IRenderPass
    {
        public:

            virtual ~IRenderPass() = default;

            virtual void BeginRenderPass(ICommandBuffer* commandBuffer, IFramebuffer* framebuffer, ISwapchain* swapchain) = 0;
            virtual void EndRenderPass(ICommandBuffer* commandBuffer)                                                     = 0;

            virtual void CreateRenderPass(IDevice* _device, ISwapchain* _swapchain) = 0;
            virtual void DestroyRenderPass(IDevice* _device)                        = 0;

            virtual RenderPassVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
