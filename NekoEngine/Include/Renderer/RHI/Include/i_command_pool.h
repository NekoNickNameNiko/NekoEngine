#pragma once

namespace RHI
{
    class IDevice;
    class CommandPoolVulkan;

    class ICommandPool
    {
        public:

            virtual ~ICommandPool() = default;

            virtual void CreateCommandPool(IDevice* _device)  = 0;
            virtual void DestroyCommandPool(IDevice* _device) = 0;

            virtual CommandPoolVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
