#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorPoolVulkan)

RHI::DescriptorPoolVulkan::~DescriptorPoolVulkan() {}

void RHI::DescriptorPoolVulkan::CreateDescriptorPool(IDevice* _device, uint32_t _maxSets)
{
    LOG(logTemp, LogRHIDescriptorPoolVulkan, "Create descriptor pool! MaxSets : ", _maxSets);
    VkDescriptorPoolSize poolSize{};
    poolSize.type            = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    poolSize.descriptorCount = _maxSets;

    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.poolSizeCount = 1;
    poolInfo.pPoolSizes    = &poolSize;

    poolInfo.maxSets = _maxSets;

    if (vkCreateDescriptorPool(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &poolInfo, nullptr, &descriptorPool) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIDescriptorPoolVulkan, "failed to create descriptor pool!");
    }
}

void RHI::DescriptorPoolVulkan::DestroyDescriptorPool(IDevice* _device) { vkDestroyDescriptorPool(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), descriptorPool, nullptr); }
