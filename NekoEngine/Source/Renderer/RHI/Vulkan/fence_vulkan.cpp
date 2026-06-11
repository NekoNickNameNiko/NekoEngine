#include <RHI/Vulkan/fence_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHIFenceVulkan)

void RHI::FenceVulkan::CreateFence(IDevice* _device)
{
    LOG(logTemp, LogRHIFenceVulkan, "Create Fence!");
    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    if (vkCreateFence(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &fenceInfo, nullptr, &fence) != VK_SUCCESS) { LOG(logFatal, LogRHIFenceVulkan, "Failed to create fence!"); }
}

void RHI::FenceVulkan::DestroyFence(IDevice* _device) { vkDestroyFence(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), fence, nullptr); }

void RHI::FenceVulkan::WaitForFence(IDevice* _device) { vkWaitForFences(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), 1, &fence, VK_TRUE, UINT64_MAX); }

void RHI::FenceVulkan::ResetFence(IDevice* _device) { vkResetFences(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), 1, &fence); }
