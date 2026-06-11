#pragma once

namespace RHI
{
    class DeviceVulkan;
    class IInstance;
    class ISemaphore;
    class ISwapchain;
    class ICommandBuffer;
    class IFence;
    class ISurface;

    enum class Result;

    class IDevice
    {
        public:

            virtual ~IDevice() = default;

            virtual Result Submit(ICommandBuffer* _cmdbuffer, ISemaphore* wait, ISemaphore* signal, IFence*) = 0;
            virtual Result Present(ISwapchain*, ISemaphore* wait, uint32_t imageIndex)            = 0;

            virtual void WaitIdle() = 0;

            virtual void CreateDevice(IInstance* _instance, ISurface* _surface) = 0;
            virtual void DestroyDevice()                                        = 0;

            virtual DeviceVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
