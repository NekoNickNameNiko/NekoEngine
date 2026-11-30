#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_descriptor_set_layout.h>
#include <RHI/Include/i_type.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorSetLayoutVulkan)

namespace RHI
{
    class DescriptorSetLayoutVulkan : public IDescriptorSetLayout
    {
            VkDescriptorSetLayout descriptorSetLayout;

            class DeviceVulkan& device;
        public:
            DescriptorSetLayoutVulkan(class DeviceVulkan& _device, const DescriptorSetLayoutDesc& _desc);
            ~DescriptorSetLayoutVulkan() override;

            VkDescriptorSetLayout& GetHandle() { return descriptorSetLayout; }
    };
}
