#include <RHI/Vulkan/texture_view_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/texture_view_vulkan.h>
#include <RHI/Vulkan/texture_vulkan.h>
#include <RHI/Vulkan/vulkan_support.h>
#include <RHI/Vulkan/helper_vulkan.h>

RHI::TextureViewVulkan::TextureViewVulkan(DeviceVulkan& _device, ITexture* _texture,const TextureViewDesc& _desc) : device(_device), textureViewDesc(_desc)
{
    VkImageViewCreateInfo info{};
    info.sType            = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    info.image            = Helper::As<TextureVulkan>(_texture)->GetHandle();
    info.viewType         = VK_IMAGE_VIEW_TYPE_2D;
    info.format           = Helper::ToVK(_desc.format);
    info.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

    if (vkCreateImageView(device.GetHandle(), &info, nullptr, &handle) != VK_SUCCESS)
        LOG(logFatal, LogTextureVulkan, "failed to create image view!");
}

RHI::TextureViewVulkan::~TextureViewVulkan()
{
    vkDestroyImageView(device.GetHandle(), handle, nullptr);
}

VkImageView_T* RHI::TextureViewVulkan::GetHandle()
{
    return handle;
}
