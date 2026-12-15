#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHICommandPoolVulkan)

RHI::CommandPoolVulkan::CommandPoolVulkan(DeviceVulkan& _device)
    :device(_device)
{
    LOG(logTemp, LogRHICommandPoolVulkan, "Create command pool!");
    // VK_COMMAND_POOL_CREATE_TRANSIENT_BIT: Hint that command buffers are rerecorded with new commands very often (may change memory allocation behavior)
    // VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT: Allow command buffers to be rerecorded individually, without this flag they all have to be reset together
    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = device.GetGraphicsQueue();

    if (vkCreateCommandPool(device.GetHandle(), &poolInfo, nullptr, &commandPool) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHICommandPoolVulkan, "failed to create command pool!");
    }
}

RHI::CommandPoolVulkan::~CommandPoolVulkan()
{
    LOG(logInfo, LogRHICommandPoolVulkan, "Command Pool destroy");
    vkDestroyCommandPool(device.GetHandle(), commandPool, nullptr);
}

void RHI::CommandPoolVulkan::Reset()
{
    vkResetCommandPool(device.GetHandle(), commandPool, 0);
}

std::unique_ptr<class RHI::ICommandBuffer> RHI::CommandPoolVulkan::AllocateCommandBuffer()
{
    return std::make_unique<RHI::CommandBufferVulkan>(device,*this);
}
