#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/instance_vulkan.h>
#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/fence_vulkan.h>
#include <RHI/Vulkan/semaphore_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Vulkan/command_pool_vulkan.h>
#include <RHI/Vulkan/buffer_vulkan.h>
#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/descriptor_sets_vulkan.h>
#include <RHI/Vulkan/descriptor_pool_vulkan.h>
#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Vulkan/shader_vulkan.h>
#include <RHI/Vulkan/vulkan_config.h>
#include <RHI/Include/i_type.h>
#include <Logs/log.h>
#include <set>

// TODO : suspicious include, make in global?
#include <RHI/Include/helper.h>


DEFINE_LOG_CATEGORY(LogRHIDeviceVulkan)

using namespace RHI;

RHI::DeviceVulkan::DeviceVulkan(void* window)
{
    instance = std::make_unique<InstanceVulkan>(window);

    LOG(logTemp, LogRHIDeviceVulkan, "Create device!");

    { // Temp surface, only for selection
        SurfaceVulkan tmp(*instance, window);
        PickPhysicalDevice(instance->GetVulkanInstanceHandle(), tmp.GetVulkanSurfaceHandle());
        FindQueueFamilies(tmp.GetVulkanSurfaceHandle());
    }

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

    VkPhysicalDeviceVulkan13Features features13{};
    features13.sType            = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    features13.dynamicRendering = VK_TRUE;
    features13.synchronization2 = VK_TRUE;

    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

    createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
    createInfo.pQueueCreateInfos    = queueCreateInfos.data();

    createInfo.pEnabledFeatures = &deviceFeatures;
    createInfo.pNext            = &features13;

    createInfo.enabledExtensionCount   = static_cast<uint32_t>(kDeviceExtensions.size());
    createInfo.ppEnabledExtensionNames = kDeviceExtensions.data();

    if (vkCreateDevice(m_physicalDevice, &createInfo, nullptr, &device) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIDeviceVulkan, "failed to create logical device!");
    }

    vkGetDeviceQueue(device, graphicsQueue.GetQueue().value(), 0, &graphicsQueueHandle);
    vkGetDeviceQueue(device, presentQueue.GetQueue().value(), 0, &presentQueueHandle);
}

RHI::DeviceVulkan::~DeviceVulkan()
{
    vkDestroyDevice(device, nullptr);
}

Result RHI::DeviceVulkan::Submit(ICommandBuffer* _cmdBuffer, ISwapchain* _swapchain, IFence* _fence)
{
    SwapchainVulkan* swap = Helper::As<SwapchainVulkan>(_swapchain);

    VkSemaphore wait = swap->GetAcquireSemaphore()->GetHandle();   
    VkSemaphore signal = swap->GetRenderFinishedSemaphore()->GetHandle();
    VkCommandBuffer cmdBuffer = Helper::As<CommandBufferVulkan>(_cmdBuffer)->GetHandle();

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkPipelineStageFlags waitStages[]       = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    VkSemaphore          signalSemaphores[] = { signal };

    VkSemaphore waitSemaphores[]    = { wait };
    submitInfo.waitSemaphoreCount   = 1;
    submitInfo.pWaitSemaphores      = waitSemaphores;
    submitInfo.pWaitDstStageMask    = waitStages;
    submitInfo.commandBufferCount   = 1;
    submitInfo.pCommandBuffers      = &cmdBuffer;
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signalSemaphores;

    if (vkQueueSubmit(graphicsQueueHandle, 1, &submitInfo, Helper::As<FenceVulkan>(_fence)->GetVulkanFenceHandle()) != VK_SUCCESS)
    {
        LOG(logError, LogRHIDeviceVulkan, "failed to submit draw command buffer!");
        return Result::Error;
    }
    return Result::Success;
}

std::unique_ptr<ISwapchain> RHI::DeviceVulkan::CreateSwapchain(void* window)
{
    return std::make_unique<SwapchainVulkan>(*this, window);
}

std::unique_ptr<ICommandPool> RHI::DeviceVulkan::CreateCommandPool()
{
    return std::make_unique<CommandPoolVulkan>(*this);
}

std::unique_ptr<IFence> RHI::DeviceVulkan::CreateFence(bool _value)
{
    return std::make_unique<FenceVulkan>(*this, _value);
}

std::unique_ptr<IPipeline> RHI::DeviceVulkan::CreatePipeline(const GraphicsPipelineDesc& _graphicsPipelineDesc)
{
    return std::make_unique<PipelineVulkan>(*this, _graphicsPipelineDesc);
}

std::unique_ptr<IDescriptorPool> RHI::DeviceVulkan::CreateDescriptorPool(uint32_t _maxSets)
{
    return std::make_unique<DescriptorPoolVulkan>(*this, _maxSets);
}

std::unique_ptr<IDescriptorSet> RHI::DeviceVulkan::CreateDescriptorSet(IDescriptorSetLayout* _layout, IDescriptorPool* _pool, IBuffer* _uniformBuffer)
{
    return std::make_unique<DescriptorSetVulkan>(*this, _layout, _pool, _uniformBuffer);
}

std::unique_ptr<IDescriptorSetLayout> RHI::DeviceVulkan::CreateDescriptorSetLayout(const DescriptorSetLayoutDesc& _desc)
{
    return std::make_unique<DescriptorSetLayoutVulkan>(*this, _desc);
}

std::unique_ptr<IBuffer> RHI::DeviceVulkan::CreateBuffer(ICommandPool* _commandPool, BufferDesc& _bufferDesc)
{
    return std::make_unique<BufferVulkan>(*this,_commandPool, _bufferDesc);
}

std::unique_ptr<IShader> RHI::DeviceVulkan::CreateShader(const char* _shaderPath, ShaderType _type)
{
    return std::make_unique<ShaderVulkan>(*this, _shaderPath, _type);
}

void RHI::DeviceVulkan::WaitIdle()
{
    vkDeviceWaitIdle(device);
}

void RHI::DeviceVulkan::PickPhysicalDevice(VkInstance instance, VkSurfaceKHR surface)
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

    if (deviceCount == 0)
    {
        throw std::runtime_error("failed to find GPUs with Vulkan support!");
    }

    std::vector<VkPhysicalDevice> physicalDevices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, physicalDevices.data());

    for (const auto& physicalDevice : physicalDevices)
    {
        m_physicalDevice = physicalDevice;
        FindQueueFamilies(surface);
        if (IsDeviceSuitable(surface))
        {
            break;
        }
    }

    if (m_physicalDevice == VK_NULL_HANDLE)
    {
        throw std::runtime_error("failed to find a suitable GPU!");
    }
}

bool RHI::DeviceVulkan::IsDeviceSuitable(VkSurfaceKHR surface)
{
    bool extensionsSupported = CheckDeviceExtensionSupport(m_physicalDevice);

    bool swapChainAdequate = false;
    if (extensionsSupported)
    {
        swapchainSupportData = QuerySwapChainSupport(m_physicalDevice, surface);
        swapChainAdequate    = !swapchainSupportData.formats.empty() && !swapchainSupportData.presentModes.empty();
    }

    return graphicsQueue.GetQueue().has_value() && presentQueue.GetQueue().has_value() && extensionsSupported && swapChainAdequate;
}

SwapChainSupportDetails RHI::DeviceVulkan::QuerySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    SwapChainSupportDetails details;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);

    if (formatCount != 0)
    {
        details.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
    }

    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);

    if (presentModeCount != 0)
    {
        details.presentModes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, details.presentModes.data());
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

    for (const auto& extension : availableExtensions)
    {
        requiredExtensions.erase(extension.extensionName);
    }

    return requiredExtensions.empty();
}

void RHI::DeviceVulkan::FindQueueFamilies(VkSurfaceKHR surface)
{
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyCount, queueFamilies.data());

    int i = 0;
    for (const auto& queueFamily : queueFamilies)
    {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            graphicsQueue.SetQueue(i);
        }

        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(m_physicalDevice, i, surface, &presentSupport);

        if (presentSupport)
        {
            presentQueue.SetQueue(i);
        }

        if (graphicsQueue.GetQueue().has_value() && presentQueue.GetQueue().has_value())
        {
            break;
        }

        i++;
    }
}
