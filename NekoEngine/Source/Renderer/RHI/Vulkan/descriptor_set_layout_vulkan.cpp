#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorSetLayoutVulkan)

RHI::DescriptorSetLayoutVulkan::~DescriptorSetLayoutVulkan() {}

void RHI::DescriptorSetLayoutVulkan::CreateDescriptorSetLayout(IDevice* _device)
{

    LOG(logTemp, LogRHIDescriptorSetLayoutVulkan, "Create descriptor set layout!");
    VkDescriptorSetLayoutBinding uboLayoutBinding{};
    uboLayoutBinding.binding            = 0;
    uboLayoutBinding.descriptorCount    = 1;
    uboLayoutBinding.descriptorType     = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    uboLayoutBinding.pImmutableSamplers = nullptr;
    uboLayoutBinding.stageFlags         = VK_SHADER_STAGE_VERTEX_BIT;

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = 1;
    layoutInfo.pBindings    = &uboLayoutBinding;

    if (vkCreateDescriptorSetLayout(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &layoutInfo, nullptr, &descriptorSetLayout) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIDescriptorSetLayoutVulkan, "failed to create descriptor set layout!");
    }
}

void RHI::DescriptorSetLayoutVulkan::DestroyDescriptorSetLayout(IDevice* _device) { vkDestroyDescriptorSetLayout(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), descriptorSetLayout, nullptr); }
