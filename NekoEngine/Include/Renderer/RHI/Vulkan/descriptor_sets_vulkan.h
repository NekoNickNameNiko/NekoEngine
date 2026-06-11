#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_descriptor_sets.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorSetVulkan)

namespace RHI
{
    class DescriptorSetVulkan : public IDescriptorSet
    {

            VkDescriptorSet descriptorSet;

        public:

            DescriptorSetVulkan() = default;
            ~DescriptorSetVulkan() override;

            void Bind(ICommandBuffer* _commandBuffer, IPipeline* _pipeline) override;

            void CreateDescriptorSets(IDevice* _device, IDescriptorSetLayout* _layout, IDescriptorPool* _pool, IBuffer* _uniformBuffer) override;
            void DestroyDescriptorSets(IDevice* _device) override;

            VkDescriptorSet& GetVulkanDescriptorSetHandle() { return descriptorSet; }

            DescriptorSetVulkan* Get_API_Vulkan() override { return this; }
    };
} // namespace RHI
