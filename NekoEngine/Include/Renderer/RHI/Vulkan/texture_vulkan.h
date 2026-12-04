#pragma once
#include <RHI/Include/i_texture.h>
#include <RHI/Include/rhi_pch.h>

DECLARE_LOG_CATEGORY_EXTERN(LogTextureVulkan)

struct VkImage_T;
struct VkImageView_T;

namespace RHI
{
    class TextureVulkan : public ITexture
    {
        class DeviceVulkan& device;

        VkImage_T*       image = nullptr;
        VkImageView_T*   view = nullptr;
        bool          ownsImage = false;            // false = swapchain, on ne détruit pas le VkImage

        uint32_t width, height;
        Format   format;

    public:
        TextureVulkan(DeviceVulkan& dev, VkImage_T* existing, uint32_t w, uint32_t h, Format f);

        // Texture qui possède son image (plus tard)
        //TextureVulkan(DeviceVulkan& dev, const TextureDesc& desc);

        ~TextureVulkan() override;

        uint32_t Width()  const override { return width; }
        uint32_t Height() const override { return height; }
        Format   GetFormat() const override { return format; }

        VkImage_T*     GetImage() const { return image; }
        VkImageView_T* GetView()  const { return view; }
    };
} // namespace RHI
