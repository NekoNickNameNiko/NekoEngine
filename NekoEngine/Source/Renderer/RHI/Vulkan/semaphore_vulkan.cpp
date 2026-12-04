#include <RHI/Vulkan/semaphore_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHISemaphoreVulkan)

RHI::SemaphoreVulkan::SemaphoreVulkan(DeviceVulkan& _device)
    :device(_device)
{
    VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    if (vkCreateSemaphore(device.GetHandle(), &semaphoreInfo, nullptr, &semaphore) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHISemaphoreVulkan, "Failed to create semaphore!");
    }
    LOG(logInfo, LogRHISemaphoreVulkan, "Created semaphore");
}

RHI::SemaphoreVulkan::~SemaphoreVulkan()
{
    vkDestroySemaphore(device.GetHandle(), semaphore, nullptr);
    LOG(logInfo, LogRHISemaphoreVulkan, "Destroy semaphore");
}
