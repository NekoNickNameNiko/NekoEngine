#include <RHI/Vulkan/texture_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>

DEFINE_LOG_CATEGORY(LogTextureVulkan)

RHI::TextureVulkan::TextureVulkan(DeviceVulkan& dev, VkImage_T* existing, uint32_t w, uint32_t h, Format f)
    : device(dev), image(existing), ownsImage(false), width(w), height(h), format(f)
{
    VkImageViewCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    info.image = image;
    info.viewType = VK_IMAGE_VIEW_TYPE_2D;
    info.format = Helper::ToVK(format);
    info.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

    if (vkCreateImageView(device.GetHandle(), &info, nullptr, &view) != VK_SUCCESS)
        LOG(logFatal, LogTextureVulkan, "failed to create image view!");
}

RHI::TextureVulkan::~TextureVulkan()
{
    LOG(logInfo, LogTextureVulkan, "Texture destroy");
    if (view)
        vkDestroyImageView(device.GetHandle(), view, nullptr);
}
