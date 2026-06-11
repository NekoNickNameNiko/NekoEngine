#pragma once


namespace RHI
{
    class FramebufferVulkan;

    class IDevice;
    class ISwapchain;
    class IRenderPass;

	class IFramebuffer
	{
            public:

				virtual ~IFramebuffer() = default;

				virtual void CreateFrameBuffer(IDevice* _device, ISwapchain* _swapchain, IRenderPass* _renderpass, uint32_t imageIndex) = 0;
				virtual void DestroyFrameBuffer(IDevice* _device) = 0;

				virtual FramebufferVulkan* Get_API_Vulkan() { return nullptr; }
	};
}