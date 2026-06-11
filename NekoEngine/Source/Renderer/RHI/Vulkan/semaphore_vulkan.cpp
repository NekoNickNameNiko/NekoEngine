#include <RHI/Vulkan/semaphore_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHISemaphoreVulkan)

void RHI::SemaphoreVulkan::CreateSemaphoreA(IDevice* _device)
{
    VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    if (vkCreateSemaphore(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), &semaphoreInfo, nullptr, &semaphore) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHISemaphoreVulkan, "Failed to create semaphore!");
    }
}

void RHI::SemaphoreVulkan::DestroySemaphore(IDevice* _device) { vkDestroySemaphore(_device->Get_API_Vulkan()->GetVulkanDeviceHandle(), semaphore, nullptr); }
