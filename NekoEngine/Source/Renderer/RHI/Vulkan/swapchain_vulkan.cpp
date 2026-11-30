#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/semaphore_vulkan.h>
#include <RHI/Vulkan/texture_vulkan.h>
#include <stdexcept>
#include <algorithm>
#include <RHI/Include/i_type.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogRHISwapchainVulkan)

RHI::SwapchainVulkan::SwapchainVulkan(DeviceVulkan& _device, void* window) : device(_device)
{
    surface                                       = std::make_unique<SurfaceVulkan>(_device.GetInstanceHandle(), window);
    RHI::SwapChainSupportDetails swapChainSupport = device.GetVulkanDeviceSwapchainData();

    VkSurfaceFormatKHR surfaceFormat = ChooseSwapSurfaceFormat(swapChainSupport.formats);
    VkPresentModeKHR   presentMode   = ChooseSwapPresentMode(swapChainSupport.presentModes);
    VkExtent2D         extent        = ChooseSwapExtent(window, swapChainSupport.capabilities);

    uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
    if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount)
    {
        imageCount = swapChainSupport.capabilities.maxImageCount;
    }

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType   = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface->GetVulkanSurfaceHandle();

    createInfo.minImageCount    = imageCount;
    createInfo.imageFormat      = surfaceFormat.format;
    createInfo.imageColorSpace  = surfaceFormat.colorSpace;
    createInfo.imageExtent      = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage       = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    uint32_t queueFamilyIndices[] = { device.GetGraphicsQueue(), device.GetPresentQueue() };

    if (device.GetGraphicsQueue() != device.GetPresentQueue())
    {
        createInfo.imageSharingMode      = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices   = queueFamilyIndices;
    }
    else
    {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    createInfo.preTransform   = swapChainSupport.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode    = presentMode;
    createInfo.clipped        = VK_TRUE;

    createInfo.oldSwapchain = VK_NULL_HANDLE;

    if (vkCreateSwapchainKHR(device.GetHandle(), &createInfo, nullptr, &swapChain) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHISwapchainVulkan, "failed to create swap chain!")
    }
    std::vector<VkImage> images(imageCount);
    vkGetSwapchainImagesKHR(device.GetHandle(), swapChain, &imageCount, images.data());

    renderTargets.resize(imageCount);
    for (size_t i = 0; i < imageCount; i++)
    {
        renderTargets[i].image = images[i];
    }

    swapChainImageFormat = surfaceFormat.format;
    swapChainExtent      = extent;

    CreateImageViews();
    CreateTexture();
    CreateSemaphoreA();
}

RHI::SwapchainVulkan::~SwapchainVulkan()
{
    for (auto& rt : renderTargets)
    {
        vkDestroyImageView(device.GetHandle(), rt.imageView, nullptr);
    }

    vkDestroySwapchainKHR(device.GetHandle(), swapChain, nullptr);
}

RHI::Result RHI::SwapchainVulkan::AcquireNextImage(int _frameIndex)
{
    currentFrame = _frameIndex;
    VkResult result = vkAcquireNextImageKHR(device.GetHandle(), swapChain, UINT64_MAX, imageAvailable[_frameIndex]->GetHandle(), VK_NULL_HANDLE, &imageIndex);

    if (result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        return RHI::Result::NeedResize;
    }
    else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
    {
        LOG(logFatal, LogRHISwapchainVulkan, "failed to acquire swap chain image!")
    }
    return RHI::Result::Success;
}

RHI::Result RHI::SwapchainVulkan::Present()
{
    VkSwapchainKHR   swapChains[] = { swapChain };
    VkSemaphore      wait         = renderFinished[imageIndex]->GetHandle();
    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores    = &wait;
    presentInfo.swapchainCount     = 1;
    presentInfo.pSwapchains        = swapChains;
    presentInfo.pImageIndices      = &imageIndex;
    presentInfo.pResults           = nullptr; // Optional

    VkResult result = vkQueuePresentKHR(device.GetGraphicsQueueHandle(), &presentInfo);

    if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
    {
        return Result::NeedResize;
    }
    else if (result != VK_SUCCESS)
    {
        LOG(logError, LogRHIDeviceVulkan, "failed to present swap chain image!");
        return Result::Error;
    }
    return Result::Success;
}

RHI::Result RHI::SwapchainVulkan::Resize(uint32_t _width, uint32_t _height)
{
    LOG(logTemp, LogRHISwapchainVulkan, "Resized : widghet", _width, ", new height :", _height)
    return RHI::Result::Error;
}

RHI::ITexture* RHI::SwapchainVulkan::GetCurrentTexture() const
{
    return renderTargets[imageIndex].texture.get();
}

VkSurfaceFormatKHR RHI::SwapchainVulkan::ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats)
{
    for (const auto& availableFormat : availableFormats)
    {
        if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB && availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        {
            return availableFormat;
        }
    }

    return availableFormats[0];
}

VkPresentModeKHR RHI::SwapchainVulkan::ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes)
{
    for (const auto& availablePresentMode : availablePresentModes)
    {
        if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
        {
            return availablePresentMode;
        }
    }

    return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D RHI::SwapchainVulkan::ChooseSwapExtent(void* window, const VkSurfaceCapabilitiesKHR& capabilities)
{
    if (capabilities.currentExtent.width != (std::numeric_limits<uint32_t>::max)())
    {
        return capabilities.currentExtent;
    }

    int width, height;
    SDL_Vulkan_GetDrawableSize(static_cast<SDL_Window*>(window), &width, &height);

    VkExtent2D actualExtent = { static_cast<uint32_t>(width), static_cast<uint32_t>(height) };

    actualExtent.width  = std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
    actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

    return actualExtent;
}

void RHI::SwapchainVulkan::CreateImageViews()
{
    for (size_t i = 0; i < renderTargets.size(); i++)
    {
        VkImageViewCreateInfo createInfo{};
        createInfo.sType                           = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        createInfo.image                           = renderTargets[i].image;
        createInfo.viewType                        = VK_IMAGE_VIEW_TYPE_2D;
        createInfo.format                          = swapChainImageFormat;
        createInfo.components.r                    = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.g                    = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.b                    = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.a                    = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.subresourceRange.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
        createInfo.subresourceRange.baseMipLevel   = 0;
        createInfo.subresourceRange.levelCount     = 1;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.layerCount     = 1;

        if (vkCreateImageView(device.GetHandle(), &createInfo, nullptr, &renderTargets[i].imageView) != VK_SUCCESS)
            throw std::runtime_error("failed to create image views!");
    }
}

void RHI::SwapchainVulkan::CreateSemaphoreA()
{
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++)
    {
        imageAvailable.push_back(new SemaphoreVulkan(device));
    }
    for (uint32_t i = 0; i < renderTargets.size(); i++)
    {
        renderFinished.push_back(new SemaphoreVulkan(device));
    }
}

void RHI::SwapchainVulkan::CreateTexture()
{
    for (RenderTarget& t : renderTargets)
    {
        t.texture = std::make_unique<TextureVulkan>(device, t.image, swapChainExtent.width, swapChainExtent.height,Helper::FromVK(swapChainImageFormat));
    }
}
