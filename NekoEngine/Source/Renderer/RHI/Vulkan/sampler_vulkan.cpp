#include <RHI/Vulkan/sampler_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/vulkan_support.h>
#include <RHI/Vulkan/helper_vulkan.h>

RHI::SamplerVulkan::SamplerVulkan(DeviceVulkan& _device, const SamplerDesc& _desc) : device(_device), samplerDesc(_desc)
{
    VkSamplerCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    info.pNext = VK_NULL_HANDLE;

    info.flags; // TODO
    info.magFilter = Helper::ToVK(_desc.magFilter);
    info.minFilter = Helper::ToVK(_desc.minFilter);
    info.mipmapMode = Helper::ToVK(_desc.mipmapMode);
    info.addressModeU     = Helper::ToVK(_desc.wrapU);
    info.addressModeV     = Helper::ToVK(_desc.wrapV);
    info.addressModeW     = Helper::ToVK(_desc.wrapW);
    info.mipLodBias       = 0.f;
    info.anisotropyEnable = _desc.anisotropyEnable;
    info.maxAnisotropy    = _desc.maxAnisotropy;
    info.compareEnable    = _desc.compareEnable;
    //info.compareOp;
    info.minLod = 0.f;
    info.maxLod = _desc.maxLod;
    //info.borderColor;
    //info.unnormalizedCoordinates;

    vkCreateSampler(device.GetHandle(), &info, nullptr, &handle);
}

RHI::SamplerVulkan::~SamplerVulkan()
{
    vkDestroySampler(device.GetHandle(), handle, nullptr);
}

VkSampler_T* RHI::SamplerVulkan::GetHandle()
{
    return handle;
}
