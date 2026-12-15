#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIDescriptorPoolVulkan)

RHI::DescriptorPoolVulkan::DescriptorPoolVulkan(DeviceVulkan& _device, uint32_t _maxSets) : device(_device)
{
    LOG(logTemp, LogRHIDescriptorPoolVulkan, "Create descriptor pool! MaxSets : ", _maxSets);
    // TODO : Remove it later
    std::array<VkDescriptorPoolSize, 3> sizes = {
        {
         { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1000 },
         { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1000 },
         { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 100 },
         }
    };

    VkDescriptorPoolSize poolSize{};
    poolSize.type            = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    poolSize.descriptorCount = 1000;

    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.maxSets       = 1000;
    poolInfo.poolSizeCount = static_cast<uint32_t>(sizes.size());
    poolInfo.pPoolSizes    = sizes.data();

    if (vkCreateDescriptorPool(device.GetHandle(), &poolInfo, nullptr, &descriptorPool) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIDescriptorPoolVulkan, "failed to create descriptor pool!");
    }
}

RHI::DescriptorPoolVulkan::~DescriptorPoolVulkan()
{
    LOG(logInfo, LogRHIDescriptorPoolVulkan, "Descriptor Pool destroy");
    vkDestroyDescriptorPool(device.GetHandle(), descriptorPool, nullptr);
}
