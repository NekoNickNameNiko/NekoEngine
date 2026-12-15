#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorSetLayoutVulkan)

RHI::DescriptorSetLayoutVulkan::DescriptorSetLayoutVulkan(DeviceVulkan& _device, const DescriptorSetLayoutDesc& _desc)
    :device(_device)
{
    LOG(logTemp, LogRHIDescriptorSetLayoutVulkan, "Create descriptor set layout!");
    std::vector<VkDescriptorSetLayoutBinding> uboLayoutBindings;
    uboLayoutBindings.reserve(_desc.bindings.size());
    for (DescriptorBinding bind : _desc.bindings)
    {
        VkDescriptorSetLayoutBinding vkb{};
        vkb.binding = bind.binding;
        vkb.descriptorCount = bind.count;
        vkb.descriptorType = Helper::ToVK (bind.type)  /*VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER*/;
        vkb.pImmutableSamplers = nullptr;
        vkb.stageFlags = Helper::ToVK(bind.stages) /*VK_SHADER_STAGE_VERTEX_BIT*/;

        uboLayoutBindings.push_back(vkb);
    }


    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = static_cast<uint32_t>(uboLayoutBindings.size());
    layoutInfo.pBindings    = uboLayoutBindings.data();

    if (vkCreateDescriptorSetLayout(_device.GetHandle(), &layoutInfo, nullptr, &descriptorSetLayout) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIDescriptorSetLayoutVulkan, "failed to create descriptor set layout!");
    }
}

RHI::DescriptorSetLayoutVulkan::~DescriptorSetLayoutVulkan()
{
    LOG(logInfo, LogRHIDescriptorSetLayoutVulkan, "Descriptor Set Layout destroy");
    vkDestroyDescriptorSetLayout(device.GetHandle(), descriptorSetLayout, nullptr);
}
