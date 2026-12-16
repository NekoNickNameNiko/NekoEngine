#include <RHI/Vulkan/descriptor_sets_vulkan.h>
#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/uniform_buffer_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Include/i_type.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorSetVulkan)

RHI::DescriptorSetVulkan::DescriptorSetVulkan(DeviceVulkan& _device, IDescriptorSetLayout* _layout, IDescriptorPool* _pool, const DescriptorWriteList& _descriptorWriteList) : device(_device)
{
    LOG(logTemp, LogRHIDescriptorSetVulkan, "Create descriptor sets !");
    VkDescriptorSetLayout layoutHandle = *Helper::As<DescriptorSetLayoutVulkan>(_layout)->GetHandle();

    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool     = Helper::As<DescriptorPoolVulkan>(_pool)->GetHandle();
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts        = &layoutHandle;

    vkAllocateDescriptorSets(device.GetHandle(), &allocInfo, &descriptorSet);

    const size_t n = _descriptorWriteList.writes.size();

    std::vector<VkDescriptorBufferInfo> bufferInfos(n);
    std::vector<VkWriteDescriptorSet>   descriptorWrites(n);

    for (size_t i = 0; i < n; ++i)
    {
        DescriptorWrite      writeDesc = _descriptorWriteList.writes[i];
        UniformBufferVulkan* buffer    = Helper::As<UniformBufferVulkan>(writeDesc.buffer);

        if (!buffer)
        {
            LOG(logError, LogRHIDescriptorSetVulkan, "DescriptorWrite has null buffer at index ", i);
            return;
        }

        const uint64_t size  = buffer->GetSize();
        const uint64_t start = writeDesc.bufferOffset;

        if (start > size)
        {
            LOG(logError, LogRHIDescriptorSetVulkan, "Binding outside of the size at index", i);
            return;
        }

        const uint64_t remaining = size - start;
        const uint64_t rng       = writeDesc.range ? writeDesc.range : remaining;

        if (rng > remaining)
        {
            LOG(logError, LogRHIDescriptorSetVulkan, "Buffer size ;", size, " bigger than max size at index", i);
            return;
        }

        bufferInfos[i].buffer = buffer->GetHandle();
        bufferInfos[i].offset = writeDesc.bufferOffset;
        bufferInfos[i].range  = writeDesc.range ? writeDesc.range : (buffer->GetSize() - writeDesc.bufferOffset);

        descriptorWrites[i].sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrites[i].dstSet          = descriptorSet;
        descriptorWrites[i].dstBinding      = writeDesc.binding;
        descriptorWrites[i].dstArrayElement = writeDesc.arrayElement;
        descriptorWrites[i].descriptorType  = Helper::ToVK(writeDesc.type);
        descriptorWrites[i].descriptorCount = writeDesc.descriptorCount;
        descriptorWrites[i].pBufferInfo     = &bufferInfos[i];
    }

    vkUpdateDescriptorSets(device.GetHandle(), static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr);
}
