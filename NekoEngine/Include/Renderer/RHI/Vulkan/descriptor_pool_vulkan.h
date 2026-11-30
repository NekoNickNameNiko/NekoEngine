#pragma once

#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_descriptor_pool.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorPoolVulkan)

namespace RHI
{
    class DescriptorPoolVulkan : public IDescriptorPool
    {
            VkDescriptorPool descriptorPool;

            class DeviceVulkan& device;
        public:

            explicit DescriptorPoolVulkan(class DeviceVulkan& _device, uint32_t _maxSets);
            ~DescriptorPoolVulkan() override;

            VkDescriptorPool GetHandle() const { return descriptorPool; }
    };
} // namespace RHI
