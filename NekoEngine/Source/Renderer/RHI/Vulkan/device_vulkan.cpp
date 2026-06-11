#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/instance_vulkan.h>
#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/fence_vulkan.h>
#include <RHI/Vulkan/semaphore_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/vulkan_config.h>
#include <RHI/Include/i_type.h>
#include <Logs/log.h>
#include <set>

DEFINE_LOG_CATEGORY(LogRHIDeviceVulkan)

using namespace RHI;

RHI::DeviceVulkan::~DeviceVulkan() {}

Result RHI::DeviceVulkan::Submit(ICommandBuffer* _cmdBuffer, ISemaphore* wait, ISemaphore* signal, IFence* _fence)
{
    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkPipelineStageFlags waitStages[]       = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    VkSemaphore          signalSemaphores[] = { *signal->Get_API_Vulkan()->GetVulkanSemaphoreHandle() };

    VkSemaphore waitSemaphores[]    = { *wait->Get_API_Vulkan()->GetVulkanSemaphoreHandle() };
    submitInfo.waitSemaphoreCount   = 1;
    submitInfo.pWaitSemaphores      = waitSemaphores;
    submitInfo.pWaitDstStageMask    = waitStages;
    submitInfo.commandBufferCount   = 1;
    submitInfo.pCommandBuffers      = &_cmdBuffer->Get_API_Vulkan()->GetVulkanCommandBufferHandle();
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signalSemaphores;

    if (vkQueueSubmit(graphicsQueueHandle, 1, &submitInfo, _fence->Get_API_Vulkan()->GetVulkanFenceHandle()) != VK_SUCCESS)
    {
        LOG(logError, LogRHIDeviceVulkan, "failed to submit draw command buffer!");
        return Result::Error;
    }
    return Result::Success;
}

Result RHI::DeviceVulkan::Present(ISwapchain* _swapchain, ISemaphore* wait, uint32_t imageIndex)
{
    VkSwapchainKHR swapChains[] = { _swapchain->Get_API_Vulkan()->GetVulkanSwapchainHandle() };

    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores    = wait->Get_API_Vulkan()->GetVulkanSemaphoreHandle();
    presentInfo.swapchainCount     = 1;
    presentInfo.pSwapchains        = swapChains;
    presentInfo.pImageIndices      = &imageIndex;
    presentInfo.pResults           = nullptr; // Optional

    VkResult result = vkQueuePresentKHR(presentQueueHandle, &presentInfo);

    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) { return Result::NeedResize; }
    else if (result != VK_SUCCESS) { LOG(logError, LogRHIDeviceVulkan, "failed to present swap chain image!"); }
    return Result::Success;
}

void RHI::DeviceVulkan::WaitIdle() { vkDeviceWaitIdle(device); }

void RHI::DeviceVulkan::CreateDevice(IInstance* _instance, ISurface* _surface)
{
    LOG(logTemp, LogRHIDeviceVulkan, "Create device!");
    PickPhysicalDevice(_instance->Get_API_Vulkan()->GetVulkanInstanceHandle(), _surface->Get_API_Vulkan()->GetVulkanSurfaceHandle());

    FindQueueFamilies(_surface->Get_API_Vulkan()->GetVulkanSurfaceHandle());

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    std::set<uint32_t>                   uniqueQueueFamilies = { graphicsQueue.GetQueue().value(), presentQueue.GetQueue().value() };

    float queuePriority = 1.0f;
    for (uint32_t queueFamily : uniqueQueueFamilies)
    {
        VkDeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = queueFamily;
        queueCreateInfo.queueCount       = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }

    VkPhysicalDeviceFeatures deviceFeatures{};

    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

    createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
    createInfo.pQueueCreateInfos    = queueCreateInfos.data();

    createInfo.pEnabledFeatures = &deviceFeatures;

    createInfo.enabledExtensionCount   = static_cast<uint32_t>(kDeviceExtensions.size());
    createInfo.ppEnabledExtensionNames = kDeviceExtensions.data();

    if (kEnableValidationLayers)
    {
        createInfo.enabledLayerCount   = static_cast<uint32_t>(kValidationLayers.size());
        createInfo.ppEnabledLayerNames = kValidationLayers.data();
    }
    else { createInfo.enabledLayerCount = 0; }

    if (vkCreateDevice(m_physicalDevice, &createInfo, nullptr, &device) != VK_SUCCESS) { LOG(logFatal, LogRHIDeviceVulkan, "failed to create logical device!"); }

    vkGetDeviceQueue(device, graphicsQueue.GetQueue().value(), 0, &graphicsQueueHandle);
    vkGetDeviceQueue(device, presentQueue.GetQueue().value(), 0, &presentQueueHandle);
}

void RHI::DeviceVulkan::DestroyDevice() { vkDestroyDevice(device, nullptr); }

void RHI::DeviceVulkan::PickPhysicalDevice(VkInstance instance, VkSurfaceKHR _surface)
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

    if (deviceCount == 0) { throw std::runtime_error("failed to find GPUs with Vulkan support!"); }

    std::vector<VkPhysicalDevice> physicalDevices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, physicalDevices.data());

    for (const auto& physicalDevice : physicalDevices)
    {
        m_physicalDevice = physicalDevice;
        FindQueueFamilies(_surface);
        if (IsDeviceSuitable(_surface)) { break; }
    }

    if (m_physicalDevice == VK_NULL_HANDLE) { throw std::runtime_error("failed to find a suitable GPU!"); }
}

bool RHI::DeviceVulkan::IsDeviceSuitable(VkSurfaceKHR _surface)
{
    bool extensionsSupported = CheckDeviceExtensionSupport(m_physicalDevice);

    bool swapChainAdequate = false;
    if (extensionsSupported)
    {
        swapchainSupportData = QuerySwapChainSupport(m_physicalDevice, _surface);
        swapChainAdequate    = !swapchainSupportData.formats.empty() && !swapchainSupportData.presentModes.empty();
    }

    return graphicsQueue.GetQueue().has_value() && presentQueue.GetQueue().has_value() && extensionsSupported && swapChainAdequate;
}

SwapChainSupportDetails RHI::DeviceVulkan::QuerySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR _surface)
{
    SwapChainSupportDetails details;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, _surface, &details.capabilities);

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, _surface, &formatCount, nullptr);

    if (formatCount != 0)
    {
        details.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, _surface, &formatCount, details.formats.data());
    }

    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, _surface, &presentModeCount, nullptr);

    if (presentModeCount != 0)
    {
        details.presentModes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, _surface, &presentModeCount, details.presentModes.data());
    }
    return details;
}

bool RHI::DeviceVulkan::CheckDeviceExtensionSupport(VkPhysicalDevice device)
{
    uint32_t extensionCount;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

    std::vector<VkExtensionProperties> availableExtensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

    std::set<std::string> requiredExtensions(kDeviceExtensions.begin(), kDeviceExtensions.end());

    for (const auto& extension : availableExtensions) { requiredExtensions.erase(extension.extensionName); }

    return requiredExtensions.empty();
}

void RHI::DeviceVulkan::FindQueueFamilies(VkSurfaceKHR _surface)
{
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyCount, queueFamilies.data());

    int i = 0;
    for (const auto& queueFamily : queueFamilies)
    {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) { graphicsQueue.SetQueue(i); }

        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(m_physicalDevice, i, _surface, &presentSupport);

        if (presentSupport) { presentQueue.SetQueue(i); }

        if (graphicsQueue.GetQueue().has_value() && presentQueue.GetQueue().has_value()) { break; }

        i++;
    }
}
