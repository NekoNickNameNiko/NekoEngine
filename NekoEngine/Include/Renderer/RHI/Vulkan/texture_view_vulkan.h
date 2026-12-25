#pragma once

#include <RHI/Include/i_texture_view.h>

struct VkImageView_T;


namespace RHI
{
    class TextureViewVulkan : public ITextureView
    {
            VkImageView_T* handle;

            class DeviceVulkan& device;
            TextureViewDesc    textureViewDesc;

        public:

            explicit TextureViewVulkan(DeviceVulkan& _device, class ITexture* _texture, const TextureViewDesc& _desc);
            ~TextureViewVulkan() override;

            VkImageView_T* GetHandle();
    };
} // namespace RHI
