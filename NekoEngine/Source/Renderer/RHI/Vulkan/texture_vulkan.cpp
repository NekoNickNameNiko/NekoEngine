#include <RHI/Vulkan/texture_vulkan.h>
#include <RHI/Vulkan/texture_view_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>

DEFINE_LOG_CATEGORY(LogTextureVulkan)

RHI::TextureVulkan::TextureVulkan(DeviceVulkan& _dev, const TextureDesc& _desc) : device(_dev), textureDesc(_desc)
{
}

RHI::TextureVulkan::TextureVulkan(DeviceVulkan& _dev, const TextureDesc& _desc, VkImage_T* _existingImage) : device(_dev), textureDesc(_desc), handle(_existingImage)
{
    ownsImage = false;
}

RHI::TextureVulkan::~TextureVulkan()
{
    if (ownsImage)
    {
        if (handle != VK_NULL_HANDLE)
            vkDestroyImage(device.GetHandle(), handle, nullptr);
        if (memory != VK_NULL_HANDLE)
            vkFreeMemory(device.GetHandle(), memory, nullptr);
    }
}

RHI::TextureType RHI::TextureVulkan::GetType() const
{
    return textureDesc.type;
}

RHI::Format RHI::TextureVulkan::GetFormat() const
{
    return textureDesc.format;
}

uint32_t RHI::TextureVulkan::Width() const
{
    return textureDesc.width;
}

uint32_t RHI::TextureVulkan::Height() const
{
    return textureDesc.height;
}

uint32_t RHI::TextureVulkan::Depth() const
{
    return textureDesc.depth;
}

uint32_t RHI::TextureVulkan::MipLevels() const
{
    return textureDesc.mipLevels;
}

uint32_t RHI::TextureVulkan::ArrayLayers() const
{
    return textureDesc.arrayLayers;
}

uint32_t RHI::TextureVulkan::SampleCount() const
{
    return textureDesc.sampleCount;
}

RHI::ITextureView* RHI::TextureVulkan::GetDefaultView()
{
    return nullptr;
}
