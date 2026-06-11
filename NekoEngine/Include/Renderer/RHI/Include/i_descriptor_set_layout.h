#pragma once

namespace RHI
{
    class IDevice;
    class DescriptorSetLayoutVulkan;
    class IDescriptorSetLayout
    {
    public:
        virtual ~IDescriptorSetLayout() = default;

        virtual void CreateDescriptorSetLayout(IDevice* _device) = 0;

        virtual void DestroyDescriptorSetLayout(IDevice* _device) = 0;

        virtual DescriptorSetLayoutVulkan* Get_API_Vulkan() { return nullptr; }
    };
}