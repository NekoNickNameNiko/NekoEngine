#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_descriptor_pool.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorPoolVulkan)

namespace RHI
{
    class DescriptorPoolVulkan : public IDescriptorPool
    {
            VkDescriptorPool descriptorPool;

        public:

            DescriptorPoolVulkan() = default;
            ~DescriptorPoolVulkan() override;

            void CreateDescriptorPool(IDevice* _device, uint32_t _maxSets) override;
            void DestroyDescriptorPool(IDevice* _device) override;

            VkDescriptorPool GetVulkanDescriptorPoolHandle() const { return descriptorPool; }

            DescriptorPoolVulkan* Get_API_Vulkan() override { return this; }
    };
} // namespace RHI
