#include <RHI/Vulkan/descriptor_sets_vulkan.h>
#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Include/i_type.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>
#include <RHI/Vulkan/sampler_vulkan.h>
#include <RHI/Vulkan/texture_view_vulkan.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorSetVulkan)

RHI::DescriptorSetVulkan::DescriptorSetVulkan(DeviceVulkan& _device, IDescriptorSetLayout* _layout, IDescriptorPool* _pool, const DescriptorWriteList& _descriptorWriteList) : device(_device)
{
    LOG(logTemp, LogRHIDescriptorSetVulkan, "Create descriptor sets!");

    const size_t n = _descriptorWriteList.writes.size();

    std::vector<VkDescriptorBufferInfo> bufferInfos(n);
    std::vector<VkDescriptorImageInfo>  imageInfos(n);
    std::vector<VkWriteDescriptorSet>   descriptorWrites(n);

    for (size_t i = 0; i < n; ++i)
    {
        const DescriptorWrite& w = _descriptorWriteList.writes[i];

        if (w.descriptorCount != 1)
        {
            LOG(logError, LogRHIDescriptorSetVulkan, "descriptorCount > 1 not supported yet (index ", i, ")");
            return;
        }

        VkWriteDescriptorSet& dw = descriptorWrites[i];
        dw.sType                 = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        dw.dstBinding            = w.binding;
        dw.dstArrayElement       = w.arrayElement;
        dw.descriptorType        = Helper::ToVK(w.type);
        dw.descriptorCount       = w.descriptorCount;

        switch (w.type)
        {
            case DescriptorType::NK_UNIFORM_BUFFER:
                {
                    BufferVulkan* buffer = Helper::As<BufferVulkan>(w.buffer);
                    if (!buffer)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan);
                        return;
                    }

                    const uint64_t size  = buffer->GetSize();
                    const uint64_t start = w.bufferOffset;
                    if (start > size)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan, "offset > size", i);
                        return;
                    }

                    const uint64_t remaining = size - start;
                    const uint64_t rng       = w.range ? w.range : remaining;
                    if (rng > remaining)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan, "range > remaining", i);
                        return;
                    }

                    bufferInfos[i] = { buffer->GetHandle(), start, rng };
                    dw.pBufferInfo = &bufferInfos[i];
                    break;
                }
            case DescriptorType::NK_STORAGE_BUFFER:
                {
                    BufferVulkan* buffer = Helper::As<BufferVulkan>(w.buffer);
                    if (!buffer)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan);
                        return;
                    }

                    const uint64_t rng = w.range ? w.range : (buffer->GetSize() - w.bufferOffset);
                    bufferInfos[i]     = { buffer->GetHandle(), w.bufferOffset, rng };
                    dw.pBufferInfo     = &bufferInfos[i];
                    break;
                }
            case DescriptorType::NK_COMBINED_IMAGE_SAMPLER:
                {
                    TextureViewVulkan* view    = Helper::As<TextureViewVulkan>(w.view);
                    SamplerVulkan*     sampler = Helper::As<SamplerVulkan>(w.sampler);
                    if (!view || !sampler)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan);
                        return;
                    }

                    imageInfos[i] = { sampler->GetHandle(), view->GetHandle(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
                    dw.pImageInfo = &imageInfos[i];
                    break;
                }
            case DescriptorType::NK_SAMPLED_IMAGE:
                {
                    TextureViewVulkan* view = Helper::As<TextureViewVulkan>(w.view);
                    if (!view)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan);
                        return;
                    }

                    imageInfos[i] = { VK_NULL_HANDLE, view->GetHandle(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
                    dw.pImageInfo = &imageInfos[i];
                    break;
                }
            case DescriptorType::NK_SAMPLER:
                {
                    auto* sampler = Helper::As<SamplerVulkan>(w.sampler);
                    if (!sampler)
                    {
                        LOG(logError, LogRHIDescriptorSetVulkan);
                        return;
                    }

                    imageInfos[i] = { sampler->GetHandle(), VK_NULL_HANDLE, VK_IMAGE_LAYOUT_UNDEFINED };
                    dw.pImageInfo = &imageInfos[i];
                    break;
                }
            default:
                LOG(logError, LogRHIDescriptorSetVulkan, "Unhandled descriptor type");
                return;
        }
    }

    VkDescriptorSetLayout layoutHandle = *Helper::As<DescriptorSetLayoutVulkan>(_layout)->GetHandle();

    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool     = Helper::As<DescriptorPoolVulkan>(_pool)->GetHandle();
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts        = &layoutHandle;

    if (vkAllocateDescriptorSets(device.GetHandle(), &allocInfo, &descriptorSet) != VK_SUCCESS)
    {
        LOG(logError, LogRHIDescriptorSetVulkan, "vkAllocateDescriptorSets failed");
        return;
    }

    for (VkWriteDescriptorSet& dw : descriptorWrites)
        dw.dstSet = descriptorSet;

    vkUpdateDescriptorSets(device.GetHandle(), static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr);
}
