    #pragma once

    namespace RHI
    {
        class IDevice;
        class IBuffer;
        class IPipeline;
        class IDescriptorSetLayout;
        class IDescriptorPool;
        class ICommandBuffer;
        class DescriptorSetVulkan;
        class IDescriptorSet
        {
            public:

                virtual ~IDescriptorSet() = default;

                virtual void Bind(ICommandBuffer* _commandBuffer, IPipeline* _pipeline) = 0;

                virtual void CreateDescriptorSets(IDevice* _device, IDescriptorSetLayout* _layout, IDescriptorPool* _pool, IBuffer* _uniformBuffer)
                    = 0;
                virtual void DestroyDescriptorSets(IDevice* _device) = 0;

                virtual DescriptorSetVulkan* Get_API_Vulkan() { return nullptr; }
        };
    }