#include <RHI/Vulkan/descriptor_sets_vulkan.h>
#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Include/i_type.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorSetVulkan)

RHI::DescriptorSetVulkan::~DescriptorSetVulkan() {}

void RHI::DescriptorSetVulkan::Bind(ICommandBuffer* _commandBuffer, IPipeline* _pipeline)
{
    vkCmdBindDescriptorSets(
        _commandBuffer->Get_API_Vulkan()->GetVulkanCommandBufferHandle(), VK_PIPELINE_BIND_POINT_GRAPHICS, _pipeline->Get_API_Vulkan()->GetVulkanPipelineLayout(), 0, 1, &descriptorSet, 0, nullptr);
}

void RHI::DescriptorSetVulkan::CreateDescriptorSets(IDevice* _device, IDescriptorSetLayout* _layout, IDescriptorPool* _pool, IBuffer* _uniformBuffer)
{
    LOG(logTemp, LogRHIDescriptorSetVulkan, "Create descriptor sets !");
    VkDescriptorSetLayout layoutHandle = _layout->Get_API_Vulkan()->GetVulkanDescriptorSetLayoutHandle();

    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType              = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool     = _pool->Get_API_Vulkan()->GetVulkanDescriptorPoolHandle();
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts        = &layoutHandle;

    vkAllocateDescriptorSets(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &allocInfo, &descriptorSet);

    VkDescriptorBufferInfo bufferInfo{};
    bufferInfo.buffer = _uniformBuffer->Get_API_Vulkan()->GetVulkanBufferHandle();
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

    vkUpdateDescriptorSets(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), 1, &descriptorWrite, 0, nullptr);
}

void RHI::DescriptorSetVulkan::DestroyDescriptorSets(IDevice* _device) {}
