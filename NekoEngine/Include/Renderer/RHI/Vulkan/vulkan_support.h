#pragma once

#include <RHI/Vulkan/vulkan_pch.h>

namespace RHI
{
    struct SwapChainSupportDetails
    {
            VkSurfaceCapabilitiesKHR        capabilities{};
            std::vector<VkSurfaceFormatKHR> formats;
            std::vector<VkPresentModeKHR>   presentModes;
    };

    // a render target can have multiple texture
    struct RenderTarget
    {
            std::unique_ptr<class TextureVulkan> texture;
    };

    struct SwapchainState
    {
            VkSwapchainKHR            handle = VK_NULL_HANDLE;
            VkFormat                  imageFormat;
            VkExtent2D                extent;
            std::vector<RenderTarget> image;
    };
} // namespace RHI
