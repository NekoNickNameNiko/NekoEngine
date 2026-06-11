#pragma once

namespace RHI
{
    class DescriptorPoolVulkan;
    class IDevice;
    class ISwapchain;

    class IDescriptorPool
    {
        public:

            virtual ~IDescriptorPool() = default;

            virtual void CreateDescriptorPool(IDevice* _device, uint32_t _maxSets) = 0;
            virtual void DestroyDescriptorPool(IDevice* _device)                        = 0;

            virtual DescriptorPoolVulkan* Get_API_Vulkan() { return nullptr; }
    };
} // namespace RHI
