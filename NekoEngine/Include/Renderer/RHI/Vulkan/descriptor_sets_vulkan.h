#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_descriptor_sets.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorSetVulkan)

struct VkDescriptorSet_T;

namespace RHI
{
    class DescriptorSetVulkan : public IDescriptorSet
    {

            VkDescriptorSet_T* descriptorSet;

            class DeviceVulkan& device;

        public:

            explicit DescriptorSetVulkan(class DeviceVulkan& _device, class IDescriptorSetLayout* _layout, class IDescriptorPool* _pool, const struct DescriptorWriteList& _descriptorWriteList);
            ~DescriptorSetVulkan() = default;

            VkDescriptorSet_T*& GetHandle()
            {
                return descriptorSet;
            }
    };
} // namespace RHI
