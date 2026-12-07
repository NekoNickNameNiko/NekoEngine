#include <RHI/Vulkan/fence_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIFenceVulkan)

RHI::FenceVulkan::FenceVulkan(DeviceVulkan& _device, bool _signaled)
    : device(_device)
{
    LOG(logTemp, LogRHIFenceVulkan, "Create Fence!");
    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = _signaled; // Default true

    if (vkCreateFence(device.GetHandle(), &fenceInfo, nullptr, &fence) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIFenceVulkan, "Failed to create fence!");
    }
}

RHI::FenceVulkan::~FenceVulkan()
{
    LOG(logInfo, LogRHIFenceVulkan, "Fence destroy");
    vkDestroyFence(device.GetHandle(), fence, nullptr);
}

void RHI::FenceVulkan::WaitForFence()
{
    vkWaitForFences(device.GetHandle(), 1, &fence, VK_TRUE, UINT64_MAX);
}

void RHI::FenceVulkan::ResetFence()
{
    vkResetFences(device.GetHandle(), 1, &fence);
}
