#pragma once

#include <RHI/Include/i_render_target.h>

namespace RHI
{
    class TextureVulkan;
    class TextureViewVulkan;

    class DeviceVulkan;

        class RenderTargetVulkan : public IRenderTarget
    {
            DeviceVulkan& device;

            std::vector<std::unique_ptr<TextureVulkan>>     colorTextures;
            std::vector<std::unique_ptr<TextureViewVulkan>> colorViews;
            std::unique_ptr<TextureVulkan>                  depthTexture;
            std::unique_ptr<TextureViewVulkan>              depthView;

            RenderTargetDesc renderTargetDesc;
        public:

            explicit RenderTargetVulkan(DeviceVulkan& _device,const RenderTargetDesc& _desc);
            ~RenderTargetVulkan() override;

            ITexture*     GetColorTexture(uint32_t _index = 0) const override;
            ITextureView* GetColorView(uint32_t _index = 0) const override;
            ITexture*     GetDepthTexture() const override;
            ITextureView* GetDepthView() const override;

            uint32_t Width() const override;
            uint32_t Height() const override;
    };
} // namespace RHI
