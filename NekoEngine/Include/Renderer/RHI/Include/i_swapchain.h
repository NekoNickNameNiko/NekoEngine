#pragma once

namespace RHI
{
    class SwapchainVulkan;
    class IDevice;
    class ISemaphore;
    class ISurface;

    enum class Result;

    class ISwapchain
    {
        public:

            ISwapchain()          = default;
            virtual ~ISwapchain() = default;

            virtual Result AcquireNextImage(IDevice* _device, ISemaphore* _semaphore, uint32_t& _imageIndex) = 0;

            virtual uint32_t GetFrameCount() const = 0;

            virtual uint32_t GetWidth() const  = 0;
            virtual uint32_t GetHeight() const = 0;

            virtual void CreateSwapchain(void* window, IDevice* _device, ISurface* _surface) = 0;
            virtual void DestroySwapchain(IDevice* _device)                                        = 0;

            virtual SwapchainVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
