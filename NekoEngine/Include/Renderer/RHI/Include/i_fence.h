#pragma once

namespace RHI
{
    class FenceVulkan;
    class IDevice;

    class IFence
    {
        public:

            virtual ~IFence()                          = default;
            virtual void CreateFence(IDevice* _device) = 0;
            virtual void DestroyFence(IDevice* _device) = 0;
            virtual void WaitForFence(IDevice* _device) = 0;
            virtual void ResetFence(IDevice* _device)   = 0;

            virtual FenceVulkan* Get_API_Vulkan() = 0;
    };
} // namespace RHI
