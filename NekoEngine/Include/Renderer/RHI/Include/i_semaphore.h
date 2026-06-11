#pragma once

namespace RHI
{
    class IDevice;
    class SemaphoreVulkan;

    class ISemaphore
    {
        public:

            virtual ~ISemaphore() = default;

            virtual void CreateSemaphoreA(IDevice* _device)  = 0;
            virtual void DestroySemaphore(IDevice* _device) = 0;

            virtual SemaphoreVulkan* Get_API_Vulkan() = 0;
    };

} // namespace RHI
