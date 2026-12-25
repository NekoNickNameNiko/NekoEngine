#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/surface_vulkan.h>
#include <RHI/Vulkan/semaphore_vulkan.h>
#include <RHI/Vulkan/texture_vulkan.h>
#include <RHI/Vulkan/texture_view_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_support.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <RHI/Include/i_type.h>
#include <Logs/log.h>
#include <Window/window.h>

#include <stdexcept>
#include <algorithm>

DEFINE_LOG_CATEGORY(LogRHISwapchainVulkan)

RHI::SwapchainVulkan::SwapchainVulkan(DeviceVulkan& _device, Window::IWindow* _window) : device(_device), window(_window)
{
    surface = std::make_unique<SurfaceVulkan>(_device.GetInstanceHandle(), window->GetHandle());
    if (CreateSwapchain(VK_NULL_HANDLE) == RHI::Result::NK_ERROR)
    {
        LOG(logFatal, LogRHISwapchainVulkan, "Swapchain create failure");
    }

    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++)
    {
        imageAvailable.push_back(new SemaphoreVulkan(device));
    }
    for (size_t i = 0; i < textures.size(); i++)
    {
        renderFinished.push_back(new SemaphoreVulkan(device));
    }
}

RHI::SwapchainVulkan::~SwapchainVulkan()
{
    LOG(logInfo, LogRHISwapchainVulkan, "Destroying Semaphore");
    for (SemaphoreVulkan* sem : imageAvailable)
    {
        delete sem;
    }
    for (SemaphoreVulkan* sem : renderFinished)
    {
        delete sem;
    }
    textureViews.clear();
    LOG(logInfo, LogRHISwapchainVulkan, "Swapchain destroy");
    vkDestroySwapchainKHR(device.GetHandle(), swapchainState->handle, nullptr);
}

RHI::Result RHI::SwapchainVulkan::AcquireNextImage(int _frameIndex)
{
    currentFrame    = _frameIndex;
    VkResult result = vkAcquireNextImageKHR(device.GetHandle(), swapchainState->handle, UINT64_MAX, imageAvailable[_frameIndex]->GetHandle(), VK_NULL_HANDLE, &imageIndex);

    if (result == VK_ERROR_OUT_OF_DATE_KHR)
    {
        return RHI::Result::NK_NEED_RESIZE;
    }
    else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
    {
        LOG(logFatal, LogRHISwapchainVulkan, "failed to acquire swap chain image!");
    }
    return RHI::Result::NK_SUCCESS;
}

RHI::Result RHI::SwapchainVulkan::Present()
{
    VkSwapchainKHR   swapChains[] = { swapchainState->handle };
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
        return Result::NK_NEED_RESIZE;
    }
    else if (result != VK_SUCCESS)
    {
        LOG(logError, LogRHIDeviceVulkan, "failed to present swap chain image!");
        return Result::NK_ERROR;
    }
    return Result::NK_SUCCESS;
}

RHI::Result RHI::SwapchainVulkan::Resize()
{
    device.WaitIdle();

    int width  = 0;
    int height = 0;
    SDL_Vulkan_GetDrawableSize(static_cast<SDL_Window*>(window->GetHandle()), &width, &height);
    if (width == 0 || height == 0)
        return Result::NK_MINIMIZED;

    LOG(logInfo, LogRHISwapchainVulkan, "Screen Size Edited, update swapchain...");
    std::unique_ptr<SwapchainState> old = std::move(swapchainState);
    if (CreateSwapchain(old->handle) != RHI::Result::NK_SUCCESS)
    {
        LOG(logWarning, LogRHISwapchainVulkan, "Screen Size Edited, update swapchain failed");
        swapchainState = std::move(old);
    }
    else
    {
        vkDestroySwapchainKHR(device.GetHandle(), old->handle, nullptr);
    }

    // Reset image index
    imageIndex = 0;
    return RHI::Result::NK_SUCCESS;
}

RHI::ITexture* RHI::SwapchainVulkan::GetCurrentTexture() const
{
    return textures[imageIndex].get();
}

RHI::ITextureView* RHI::SwapchainVulkan::GetCurrentTextureView() const
{
    return textureViews[imageIndex].get();
}

RHI::SemaphoreVulkan* RHI::SwapchainVulkan::GetAcquireSemaphore() const
{
    return imageAvailable[currentFrame];
}

RHI::SemaphoreVulkan* RHI::SwapchainVulkan::GetRenderFinishedSemaphore() const
{
    return renderFinished[imageIndex];
}

VkSwapchainKHR_T* RHI::SwapchainVulkan::GetHandle() const
{
    return swapchainState->handle;
}

RHI::Format RHI::SwapchainVulkan::GetFormat() const
{
    return Helper::FromVK(swapchainState->imageFormat);
}

uint32_t RHI::SwapchainVulkan::GetWidth() const
{
    return swapchainState->extent.width;
}

uint32_t RHI::SwapchainVulkan::GetHeight() const
{
    return swapchainState->extent.height;
}

uint32_t RHI::SwapchainVulkan::GetFrameCount() const
{
    return (uint32_t)textures.size();
}

uint32_t RHI::SwapchainVulkan::GetImageIndex() const
{
    return imageIndex;
}

namespace RHI
{
    static VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& _availableFormats)
    {
        // TODO : Dynamics edits abstract version
        for (const auto& availableFormat : _availableFormats)
        {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB && availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                return availableFormat;
            }
        }

        return _availableFormats[0];
    }

    static VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& _availablePresentModes)
    {
        for (const auto& availablePresentMode : _availablePresentModes)
        {
            // TODO : Dynamics edits abstract version
            if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
            {
                return availablePresentMode;
            }
        }

        return VK_PRESENT_MODE_FIFO_KHR;
    }

    static VkExtent2D ChooseSwapExtent(void* _window, const VkSurfaceCapabilitiesKHR& _capabilities)
    {
        if (_capabilities.currentExtent.width != (std::numeric_limits<uint32_t>::max)())
        {
            return _capabilities.currentExtent;
        }

        int width  = 0;
        int height = 0;
        SDL_Vulkan_GetDrawableSize(static_cast<SDL_Window*>(_window), &width, &height);

        VkExtent2D actualExtent = { static_cast<uint32_t>(width), static_cast<uint32_t>(height) };

        actualExtent.width  = std::clamp(actualExtent.width, _capabilities.minImageExtent.width, _capabilities.maxImageExtent.width);
        actualExtent.height = std::clamp(actualExtent.height, _capabilities.minImageExtent.height, _capabilities.maxImageExtent.height);

        return actualExtent;
    }
} // namespace RHI

RHI::Result RHI::SwapchainVulkan::CreateSwapchain(VkSwapchainKHR_T* _oldSwapchain)
{
    swapchainState = std::make_unique<SwapchainState>();

    RHI::SwapChainSupportDetails swapChainSupport = device.QuerySwapChainSupport(surface->GetHandle());

    VkSurfaceFormatKHR surfaceFormat = ChooseSwapSurfaceFormat(swapChainSupport.formats);
    VkPresentModeKHR   presentMode   = ChooseSwapPresentMode(swapChainSupport.presentModes);
    VkExtent2D         extent        = ChooseSwapExtent(window->GetHandle(), swapChainSupport.capabilities);

    uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
    if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount)
    {
        imageCount = swapChainSupport.capabilities.maxImageCount;
    }

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType        = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface      = surface->GetHandle();
    createInfo.oldSwapchain = _oldSwapchain; // old swapchain , after resize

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

    if (vkCreateSwapchainKHR(device.GetHandle(), &createInfo, nullptr, &swapchainState->handle) != VK_SUCCESS)
    {
        LOG(logError, LogRHISwapchainVulkan, "failed to create swap chain!");
        return RHI::Result::NK_ERROR;
    }
    std::vector<VkImage> images(imageCount);
    textures.resize(imageCount);
    textureViews.resize(imageCount);

    vkGetSwapchainImagesKHR(device.GetHandle(), swapchainState->handle, &imageCount, images.data());
    for (uint32_t i = 0; i < imageCount ; ++i)
    {
        TextureDesc desc{};
        desc.type   = TextureType::NK_TEXTURE_2D;
        desc.format = Helper::FromVK(surfaceFormat.format);
        desc.width  = extent.width;
        desc.height = extent.height;
        desc.usage  = TextureUsage::NK_COLOR_ATTACHMENT | TextureUsage::NK_PRESENT;

        // Note: Here we are creating texture without going through device to prevent
        // over abstracting, if in other API or future there need anything then we
        // can move it to the device
        textures[i] = std::make_unique<TextureVulkan>(device, desc, images[i]);

        TextureViewDesc viewDesc{};
        viewDesc.format = Helper::FromVK(surfaceFormat.format);
        
        textureViews[i] = device.CreateTextureView(textures[i].get(), viewDesc);
    }

    swapchainState->imageFormat = surfaceFormat.format;
    swapchainState->extent      = extent;

    return RHI::Result::NK_SUCCESS;
}
