#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_descriptor_sets.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorSetVulkan)

namespace RHI
{
    class DescriptorSetVulkan : public IDescriptorSet
    {

            VkDescriptorSet descriptorSet;

            class DeviceVulkan& device;

        public:

            explicit DescriptorSetVulkan(class DeviceVulkan& _device, class IDescriptorSetLayout* _layout, class IDescriptorPool* _pool, class IBuffer* _uniformBuffer);
            ~DescriptorSetVulkan() override;

            VkDescriptorSet& GetHandle()
            {
                return descriptorSet;
            }
    };
} // namespace RHI
