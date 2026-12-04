#pragma once

#include <RHI/Include/rhi_pch.h>
#include <RHI/Include/i_descriptor_pool.h>

DECLARE_LOG_CATEGORY_EXTERN(LogRHIDescriptorPoolVulkan)

struct VkDescriptorPool_T;

namespace RHI
{
    class DescriptorPoolVulkan : public IDescriptorPool
    {
            VkDescriptorPool_T* descriptorPool;

            class DeviceVulkan& device;

        public:

            explicit DescriptorPoolVulkan(class DeviceVulkan& _device, uint32_t _maxSets);
            ~DescriptorPoolVulkan() override;

            VkDescriptorPool_T* GetHandle() const
            {
                return descriptorPool;
            }
    };
} // namespace RHI
