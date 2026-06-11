#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogCommandPoolVulkan)

RHI::CommandPoolVulkan::~CommandPoolVulkan() {}

void RHI::CommandPoolVulkan::CreateCommandPool(IDevice* _device)
{
    LOG(logTemp, LogCommandPoolVulkan, "Create command pool!");
    // VK_COMMAND_POOL_CREATE_TRANSIENT_BIT: Hint that command buffers are rerecorded with new commands very often (may change memory allocation behavior)
    // VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT: Allow command buffers to be rerecorded individually, without this flag they all have to be reset together
    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = _device->Get_API_Vulkan()->GetGraphicsQueue();

    if (vkCreateCommandPool(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &poolInfo, nullptr, &commandPool) != VK_SUCCESS)
    {
        LOG(logFatal, LogCommandPoolVulkan, "failed to create command pool!");
    }
}

void RHI::CommandPoolVulkan::DestroyCommandPool(IDevice* _device) { vkDestroyCommandPool(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), commandPool, nullptr); }
