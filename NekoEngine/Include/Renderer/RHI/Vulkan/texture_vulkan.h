#pragma once
#include <RHI/Include/i_texture.h>
#include <RHI/Include/rhi_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogTextureVulkan)

struct VkImage_T;
struct VkDeviceMemory_T;

namespace RHI
{
    class TextureVulkan : public ITexture
    {
            class DeviceVulkan& device;

            VkImage_T*        handle     = nullptr;
            VkDeviceMemory_T* memory    = nullptr;
            bool              ownsImage = true;

            TextureDesc textureDesc;

        public:

            TextureVulkan(DeviceVulkan& _dev, const TextureDesc& _desc);

            TextureVulkan(DeviceVulkan& _de, const TextureDesc& _desc, VkImage_T* _existingImage);

            ~TextureVulkan() override;

            TextureType GetType() const override;
            Format      GetFormat() const override;
            uint32_t    Width() const override;
            uint32_t    Height() const override;
            uint32_t    Depth() const override;
            uint32_t    MipLevels() const override;
            uint32_t    ArrayLayers() const override;
            uint32_t    SampleCount() const override;

            ITextureView* GetDefaultView() override;

            VkImage_T* GetHandle() const
            {
                return handle;
            }
    };
} // namespace RHI
