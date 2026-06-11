#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_descriptor_set_layout.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorSetLayoutVulkan)

namespace RHI
{
    class DescriptorSetLayoutVulkan : public IDescriptorSetLayout
    {
            VkDescriptorSetLayout descriptorSetLayout;

        public:
            ~DescriptorSetLayoutVulkan() override;

            void CreateDescriptorSetLayout(IDevice* _device) override;

            void DestroyDescriptorSetLayout(IDevice* _device) override;

            DescriptorSetLayoutVulkan* Get_API_Vulkan() override { return this; }

            VkDescriptorSetLayout& GetVulkanDescriptorSetLayoutHandle() { return descriptorSetLayout; }
    };
}
