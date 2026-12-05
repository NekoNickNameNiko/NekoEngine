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

RHI::DescriptorSetVulkan::DescriptorSetVulkan(DeviceVulkan& _device, IDescriptorSetLayout* _layout, IDescriptorPool* _pool, IUniformBuffer* _uniformBuffer) : device(_device)
{
    LOG(logTemp, LogRHIDescriptorSetVulkan, "Create descriptor sets !");
    VkDescriptorSetLayout layoutHandle = *Helper::As<DescriptorSetLayoutVulkan>(_layout)->GetHandle();

    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool     = Helper::As<DescriptorPoolVulkan>(_pool)->GetHandle();
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts        = &layoutHandle;

    vkAllocateDescriptorSets(device.GetHandle(), &allocInfo, &descriptorSet);

    VkDescriptorBufferInfo bufferInfo{};
    bufferInfo.buffer = Helper::As<UniformBufferVulkan>(_uniformBuffer)->GetHandle();
    bufferInfo.offset = 0;
    bufferInfo.range  = sizeof(UniformBufferObject);

    VkWriteDescriptorSet descriptorWrite{};
    descriptorWrite.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    descriptorWrite.dstSet          = descriptorSet;
    descriptorWrite.dstBinding      = 0;
    descriptorWrite.dstArrayElement = 0;
    descriptorWrite.descriptorType  = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    descriptorWrite.descriptorCount = 1;
    descriptorWrite.pBufferInfo     = &bufferInfo;

    vkUpdateDescriptorSets(device.GetHandle(), 1, &descriptorWrite, 0, nullptr);
}

RHI::DescriptorSetVulkan::~DescriptorSetVulkan()
{
}
