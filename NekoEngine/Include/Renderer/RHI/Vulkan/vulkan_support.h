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

    struct SwapchainState
    {
            VkSwapchainKHR            handle = VK_NULL_HANDLE;
            VkFormat                  imageFormat;
            VkExtent2D                extent;
    };

    struct ImageState
    {
            VkImage  image;
            VkFormat imageFormat;
    };
} // namespace RHI
