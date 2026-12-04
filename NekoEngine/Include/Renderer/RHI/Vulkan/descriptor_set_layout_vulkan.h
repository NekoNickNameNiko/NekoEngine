#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_descriptor_set_layout.h>
#include <RHI/Include/i_type.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorSetLayoutVulkan)

struct VkDescriptorSetLayout_T;

namespace RHI
{
    class DescriptorSetLayoutVulkan : public IDescriptorSetLayout
    {
            VkDescriptorSetLayout_T* descriptorSetLayout;

            class DeviceVulkan& device;

        public:

            DescriptorSetLayoutVulkan(class DeviceVulkan& _device, const DescriptorSetLayoutDesc& _desc);
            ~DescriptorSetLayoutVulkan() override;

            VkDescriptorSetLayout_T** GetHandle()
            {
                return &descriptorSetLayout;
            }
    };
} // namespace RHI
